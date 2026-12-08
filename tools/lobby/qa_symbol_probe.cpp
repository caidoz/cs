// Read-only diagnostics for explicitly named isolated QA executables.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#pragma comment(lib,"dbghelp.lib")
int main(int argc,char** argv){
 if(argc<2)return 2;
 HANDLE process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ,FALSE,strtoul(argv[1],nullptr,10));
 char path[MAX_PATH]={};DWORD length=MAX_PATH;
 if(!process||!QueryFullProcessImageNameA(process,0,path,&length))return 3;
 const char* leaf=strrchr(path,'\\');
 const char* expected="C:\\Users\\polyp\\Desktop\\CP\\cs\\proj.win32\\Debug.win32\\";
 if(_strnicmp(path,expected,strlen(expected)))return 4;
 if(!leaf||(_stricmp(leaf+1,"cs.qa6h.matchloop.exe")&&_stricmp(leaf+1,"cs.qa-followup.exe")&&_stricmp(leaf+1,"cs.exe")))return 4;
 char directory[MAX_PATH];strcpy_s(directory,path);*strrchr(directory,'\\')=0;
 SymSetOptions(SYMOPT_LOAD_LINES|SYMOPT_UNDNAME|SYMOPT_DEFERRED_LOADS);
 if(!SymInitialize(process,directory,TRUE))return 5;
 if(argc>2){
  for(int i=2;i<argc;++i){char storage[sizeof(SYMBOL_INFO)+MAX_SYM_NAME]={};auto symbol=(SYMBOL_INFO*)storage;symbol->SizeOfStruct=sizeof(SYMBOL_INFO);symbol->MaxNameLen=MAX_SYM_NAME;DWORD64 displacement=0;
   if(SymFromAddr(process,_strtoui64(argv[i],nullptr,16),&displacement,symbol))std::printf("%s %s+%llx\n",argv[i],symbol->Name,displacement);else std::printf("%s unavailable %lu\n",argv[i],GetLastError());
  }SymCleanup(process);CloseHandle(process);return 0;
 }
 const char* names[]={"totalFontLabelCnt","curFontLabelCnt","totalBufferCnt","curBufferCnt","totalRenderCnt","curRenderCnt","curTextLabelCnt","wholeFrame"};
 for(const char* name:names){
  char storage[sizeof(SYMBOL_INFO)+MAX_SYM_NAME]={};auto symbol=(SYMBOL_INFO*)storage;symbol->SizeOfStruct=sizeof(SYMBOL_INFO);symbol->MaxNameLen=MAX_SYM_NAME;
  int value=0;SIZE_T read=0;
  if(SymFromName(process,name,symbol)&&ReadProcessMemory(process,(LPCVOID)(ULONG_PTR)symbol->Address,&value,sizeof(value),&read)&&read==sizeof(value))std::printf("%s=%d address=%llx\n",name,value,symbol->Address);
  else std::printf("%s unavailable error=%lu\n",name,GetLastError());
 }
 SymCleanup(process);CloseHandle(process);return 0;
}
