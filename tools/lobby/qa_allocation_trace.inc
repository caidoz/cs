// Archived opt-in debug-only CRT lifetime probe used for QA-072.
// Not included by the game. During diagnosis it was temporarily included by
// Core.cpp with QaAllocationTrace::tick() at Core::Run entry, then removed.
// No account or gameplay mutation. Collisions/dropped stacks undercount live
// allocations, so correlate the retained callsites with OS process metrics.
#if defined(_WIN32) && defined(_DEBUG)
#include <crtdbg.h>
#include <malloc.h>
#include <climits>
namespace QaAllocationTrace {
struct Allocation {long request;size_t size;unsigned bucket;};
struct Bucket {DWORD hash;void* stack[20];unsigned depth;long long bytes,blocks,total;};
static Allocation* allocations=nullptr;static Bucket buckets[4096]={};
static SRWLOCK lock=SRWLOCK_INIT;static thread_local bool inside=false;
static _CRT_ALLOC_HOOK previous=nullptr;static char destination[MAX_PATH]={};
static unsigned long long dropped=0;static ULONGLONG nextReport=0;
static int __cdecl hook(int operation,void* data,size_t size,int use,long request,const unsigned char* file,int line){
 if(inside)return TRUE;inside=true;
 if(previous&&!previous(operation,data,size,use,request,file,line)){inside=false;return FALSE;}
 long old=0;
 if(data&&(operation==_HOOK_FREE||operation==_HOOK_REALLOC)){
  const size_t actual=_msize_dbg(data,use);if(actual!=(size_t)-1&&actual<=UINT_MAX)_CrtIsMemoryBlock(data,(unsigned)actual,&old,nullptr,nullptr);
 }
 void* stack[20]={};DWORD hash=0;unsigned depth=0;
 if(operation!=_HOOK_FREE&&size>=256)depth=CaptureStackBackTrace(1,20,stack,&hash);
 AcquireSRWLockExclusive(&lock);
 if(old){auto& entry=allocations[(unsigned)old&((1<<20)-1)];if(entry.request==old){buckets[entry.bucket].bytes-=entry.size;--buckets[entry.bucket].blocks;entry.request=0;}}
 if(depth){
  unsigned bucket=hash&4095;unsigned attempts=0;
  while(buckets[bucket].depth&&(buckets[bucket].hash!=hash||buckets[bucket].depth!=depth||memcmp(buckets[bucket].stack,stack,depth*sizeof(void*)))){bucket=(bucket+1)&4095;if(++attempts==4096)break;}
  if(attempts<4096){
   auto& group=buckets[bucket];if(!group.depth){group.hash=hash;group.depth=depth;memcpy(group.stack,stack,depth*sizeof(void*));}
   auto& entry=allocations[(unsigned)request&((1<<20)-1)];
   if(entry.request){buckets[entry.bucket].bytes-=entry.size;--buckets[entry.bucket].blocks;++dropped;}
   entry={request,size,bucket};group.bytes+=size;++group.blocks;group.total+=size;
  }else ++dropped;
 }
 ReleaseSRWLockExclusive(&lock);inside=false;return TRUE;
}
static void tick(){
 static bool initialized=false;
 if(!initialized){
  const char* path=getenv("CS_QA_ALLOC_TRACE_PATH");if(!path){initialized=true;return;}
  static ULONGLONG battleAt=0;if(drawHandle!=MD_PLAY)return;if(!battleAt){battleAt=GetTickCount64();return;}if(GetTickCount64()-battleAt<30000)return;
  initialized=true;
  const char* prefix="C:/Users/polyp/Desktop/CP/cs/output/qa-followup-20261207/";
  if(strncmp(path,prefix,strlen(prefix))||strlen(path)>=MAX_PATH)return;
  strcpy_s(destination,path);allocations=(Allocation*)VirtualAlloc(nullptr,sizeof(Allocation)*(1<<20),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
  if(!allocations)return;previous=_CrtSetAllocHook(hook);nextReport=GetTickCount64()+10000;
 }
 if(!allocations||GetTickCount64()<nextReport)return;nextReport=GetTickCount64()+10000;
 inside=true;FILE* report=fopen(destination,"w");
 if(report){
  static Bucket snapshot[4096];AcquireSRWLockExclusive(&lock);memcpy(snapshot,buckets,sizeof(snapshot));const auto lost=dropped;ReleaseSRWLockExclusive(&lock);
  fprintf(report,"dropped=%llu\n",lost);
  for(unsigned n=0;n<4096;++n){const auto& b=snapshot[n];if(b.bytes<65536)continue;fprintf(report,"bucket=%u live=%lld blocks=%lld allocated=%lld stack=",n,b.bytes,b.blocks,b.total);for(unsigned j=0;j<b.depth;++j)fprintf(report,"%p,",b.stack[j]);fprintf(report,"\n");}
  fclose(report);
 }
 inside=false;
}
}
#else
namespace QaAllocationTrace {static void tick(){}}
#endif
