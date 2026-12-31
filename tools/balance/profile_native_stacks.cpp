// Read-only 32-bit Windows sampling profiler for the native game main thread.
#define NOMINMAX
#include <Windows.h>
#include <TlHelp32.h>
#include <DbgHelp.h>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#pragma comment(lib,"dbghelp.lib")
int main(int argc,char** argv){
 if(argc!=4)return 2;const DWORD pid=std::strtoul(argv[1],nullptr,10);
 HANDLE process=OpenProcess(PROCESS_QUERY_INFORMATION|PROCESS_VM_READ|SYNCHRONIZE,FALSE,pid);if(!process)return 3;
 DWORD threadId=0;ULONGLONG earliest=~0ULL;HANDLE threads=CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD,0);
 THREADENTRY32 entry={sizeof(entry)};
 for(BOOL ok=Thread32First(threads,&entry);ok;ok=Thread32Next(threads,&entry))if(entry.th32OwnerProcessID==pid){
  HANDLE thread=OpenThread(THREAD_QUERY_INFORMATION,FALSE,entry.th32ThreadID);FILETIME born,exit,kernel,user;
  if(thread&&GetThreadTimes(thread,&born,&exit,&kernel,&user)){ULARGE_INTEGER t;t.LowPart=born.dwLowDateTime;t.HighPart=born.dwHighDateTime;if(t.QuadPart<earliest){earliest=t.QuadPart;threadId=entry.th32ThreadID;}}
  if(thread)CloseHandle(thread);
 }
 CloseHandle(threads);HANDLE thread=OpenThread(THREAD_GET_CONTEXT|THREAD_SUSPEND_RESUME|THREAD_QUERY_INFORMATION,FALSE,threadId);if(!thread)return 4;
 SymSetOptions(SYMOPT_UNDNAME|SYMOPT_DEFERRED_LOADS|SYMOPT_LOAD_LINES);
 if(!SymInitialize(process,nullptr,TRUE))return 5;
 std::map<DWORD64,std::string> names;std::map<std::string,int> inclusive,leaves,chains;int samples=0;
 const ULONGLONG deadline=GetTickCount64()+(ULONGLONG)(std::atof(argv[2])*1000);
 while(GetTickCount64()<deadline&&WaitForSingleObject(process,0)==WAIT_TIMEOUT){
  std::vector<DWORD64> addresses;
  if(SuspendThread(thread)!=(DWORD)-1){
   CONTEXT context={};context.ContextFlags=CONTEXT_FULL;
   if(GetThreadContext(thread,&context)){
    STACKFRAME64 frame={};frame.AddrPC.Offset=context.Eip;frame.AddrPC.Mode=AddrModeFlat;frame.AddrFrame.Offset=context.Ebp;frame.AddrFrame.Mode=AddrModeFlat;frame.AddrStack.Offset=context.Esp;frame.AddrStack.Mode=AddrModeFlat;
    addresses.push_back(context.Eip);
    for(int n=0;n<32&&StackWalk64(IMAGE_FILE_MACHINE_I386,process,thread,&frame,&context,nullptr,SymFunctionTableAccess64,SymGetModuleBase64,nullptr);++n){if(!frame.AddrPC.Offset)break;addresses.push_back(frame.AddrPC.Offset);}
   }
   ResumeThread(thread);
  }
  if(!addresses.empty()){
   ++samples;std::map<std::string,bool> seen;std::string chain;
   for(size_t n=0;n<addresses.size();++n){const DWORD64 address=addresses[n];auto found=names.find(address);
    if(found==names.end()){
     char storage[sizeof(SYMBOL_INFO)+2048]={};auto* symbol=(SYMBOL_INFO*)storage;symbol->SizeOfStruct=sizeof(SYMBOL_INFO);symbol->MaxNameLen=2047;DWORD64 displacement=0;char fallback[80];std::snprintf(fallback,sizeof(fallback),"0x%llx",address);
     std::string name=fallback;
     if(SymFromAddr(process,address,&displacement,symbol))name=symbol->Name;
     else {IMAGEHLP_MODULE64 module={};module.SizeOfStruct=sizeof(module);if(SymGetModuleInfo64(process,address,&module))name=std::string(module.ModuleName)+"+"+std::to_string(address-module.BaseOfImage);}
     found=names.emplace(address,name).first;
    }
    if(!seen[found->second]){++inclusive[found->second];seen[found->second]=true;}if(n==0)++leaves[found->second];
    if(n<16){if(!chain.empty())chain+=" <- ";chain+=found->second;}
   }++chains[chain];
  }
  Sleep(5);
 }
 FILE* out=std::fopen(argv[3],"w");if(!out)return 6;
 std::fprintf(out,"samples=%d pid=%lu thread=%lu\n",samples,pid,threadId);
 for(const auto* table:{&leaves,&inclusive,&chains}){
  std::fprintf(out,"%s\n",table==&leaves?"LEAF":table==&inclusive?"INCLUSIVE":"STACKS");std::vector<std::pair<int,std::string>> rows;for(const auto& pair:*table)rows.emplace_back(pair.second,pair.first);std::sort(rows.rbegin(),rows.rend());
  for(size_t n=0;n<std::min(size_t(70),rows.size());++n)std::fprintf(out,"%6.2f%% %5d %s\n",100.*rows[n].first/std::max(1,samples),rows[n].first,rows[n].second.c_str());
 }
 std::fclose(out);SymCleanup(process);CloseHandle(thread);CloseHandle(process);return 0;
}
