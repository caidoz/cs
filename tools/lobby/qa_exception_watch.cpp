// Same-bitness, read-only exception capture for named isolated native QA games.
// Debug loop contract: https://learn.microsoft.com/en-us/windows/win32/debug/writing-the-debugger-s-main-loop
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#pragma comment(lib,"dbghelp.lib")
int main(int argc,char** argv){
 if(argc!=3){std::puts("usage: qa-exception-watch PID output-directory");return 2;}
 const DWORD pid=strtoul(argv[1],nullptr,10);char image[MAX_PATH]={};DWORD imageSize=MAX_PATH;
 HANDLE process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ,FALSE,pid);
 if(!process||!QueryFullProcessImageNameA(process,0,image,&imageSize)){std::printf("FAIL process access %lu\n",GetLastError());return 3;}
 const char* leaf=strrchr(image,'\\');
 const char* allowed[]={"cs.qa5h.asan.exe","cs.qa5h.asan-final.exe","cs.qa5h.asan-fallen.exe","cs.qa10h.asan.exe","cs.qa10h.asan-final.exe","cs.qa10h.asan-scroll.exe","cs.qa10h.asan-party.exe","cs.qa10h.asan-ui.exe","cs.qa10h.seed-audit.exe","cs.qa10h.current.asan.frozen.exe","cs.qa10h.current.frozen.exe","cs.qa10h.ready.frozen.exe","cs.qa10h.ready2.frozen.exe","cs.qa10h.ready2.asan.frozen.exe","cs.qa10h.ready.asan.frozen.exe","cs.qa8h.exe","cs.qa8h.asan.exe","cs.qa8h.asan-current.exe","cs.qa8h.asan-current.frozen.exe","cs.qa10h.verified.frozen.exe","cs.qa10h.verified.asan.frozen.exe"};
 bool named=false;if(leaf)for(const char* candidate:allowed)if(!_stricmp(leaf+1,candidate)){named=true;break;}
 if(!named){CloseHandle(process);std::puts("FAIL only this session's named QA executable is allowed");return 4;}
 char folder[MAX_PATH]={};GetFullPathNameA(argv[2],MAX_PATH,folder,nullptr);
 const std::string expected="C:\\Users\\polyp\\Desktop\\CP\\cs\\output\\qa-autonomous-5h-20261207\\";
 const std::string expected10="C:\\Users\\polyp\\Desktop\\CP\\cs\\output\\qa10h-20261208\\";
 const std::string expectedNew="C:\\Users\\polyp\\Desktop\\CP\\cs\\output\\qa10h-20261210\\";
 const std::string expected8="C:\\Users\\polyp\\Desktop\\CP\\cs\\output\\qa8h-20261209\\";
 if(std::string(folder).compare(0,expectedNew.size(),expectedNew)&&std::string(folder).compare(0,expected.size(),expected)&&std::string(folder).compare(0,expected10.size(),expected10)&&std::string(folder).compare(0,expected8.size(),expected8)){CloseHandle(process);std::puts("FAIL dump output escapes the isolated QA directory");return 5;}
 CreateDirectoryA(folder,nullptr);
 if(!DebugActiveProcess(pid)){std::printf("FAIL debugger attach %lu\n",GetLastError());CloseHandle(process);return 6;}
 if(!DebugSetProcessKillOnExit(FALSE)){DebugActiveProcessStop(pid);CloseHandle(process);return 7;}
 std::printf("ATTACHED pid=%lu read_only=1 kill_on_exit=0\n",pid);std::fflush(stdout);
 const auto began=GetTickCount64();bool attachBreakpoint=true;unsigned captures=0;
 while(GetTickCount64()-began<36000000ULL){
  DEBUG_EVENT event={};if(!WaitForDebugEvent(&event,500)){if(GetLastError()==ERROR_SEM_TIMEOUT)continue;break;}
  DWORD status=DBG_CONTINUE;bool exited=false;
  if(event.dwDebugEventCode==CREATE_PROCESS_DEBUG_EVENT){if(event.u.CreateProcessInfo.hFile)CloseHandle(event.u.CreateProcessInfo.hFile);}
  if(event.dwDebugEventCode==LOAD_DLL_DEBUG_EVENT){if(event.u.LoadDll.hFile)CloseHandle(event.u.LoadDll.hFile);}
  if(event.dwDebugEventCode==EXCEPTION_DEBUG_EVENT){
   const auto& info=event.u.Exception;const DWORD code=info.ExceptionRecord.ExceptionCode;
   if(attachBreakpoint&&code==EXCEPTION_BREAKPOINT){attachBreakpoint=false;status=DBG_CONTINUE;}
   else{
    status=DBG_EXCEPTION_NOT_HANDLED;
    if(!info.dwFirstChance){
     char path[MAX_PATH];std::snprintf(path,sizeof(path),"%s\\second-chance-%lu-%08lx-%u.dmp",folder,pid,code,++captures);
     HANDLE file=CreateFileA(path,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
     HANDLE thread=OpenThread(THREAD_GET_CONTEXT|THREAD_QUERY_INFORMATION,FALSE,event.dwThreadId);
     CONTEXT context={};context.ContextFlags=CONTEXT_FULL;const bool got=thread&&GetThreadContext(thread,&context);
     EXCEPTION_RECORD record=info.ExceptionRecord;EXCEPTION_POINTERS pointers={&record,&context};
     MINIDUMP_EXCEPTION_INFORMATION details={event.dwThreadId,&pointers,FALSE};
     const BOOL ok=file!=INVALID_HANDLE_VALUE&&MiniDumpWriteDump(process,pid,file,MiniDumpWithFullMemory,got?&details:nullptr,nullptr,nullptr);
     std::printf("SECOND_CHANCE code=%08lx thread=%lu address=%p dump=%d context=%d error=%lu path=%s\n",code,event.dwThreadId,record.ExceptionAddress,(int)ok,(int)got,GetLastError(),path);std::fflush(stdout);
     if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);if(thread)CloseHandle(thread);
    }
   }
  }
  if(event.dwDebugEventCode==EXIT_PROCESS_DEBUG_EVENT){std::printf("EXIT code=%lu captured=%u\n",event.u.ExitProcess.dwExitCode,captures);exited=true;}
  ContinueDebugEvent(event.dwProcessId,event.dwThreadId,status);
  if(exited){CloseHandle(process);return captures?1:0;}
 }
 DebugActiveProcessStop(pid);CloseHandle(process);std::printf("DETACHED captured=%u\n",captures);return captures?1:0;
}
