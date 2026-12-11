// Isolated runtime compatibility probe. No game/Cocos code or live endpoints.
#include <cstdio>
#include <cstring>
#include <curl/curl.h>
static size_t discard(char*,size_t n,size_t size,void*){return n*size;}
int main(int argc,char** argv){
 if(argc!=2||std::strncmp(argv[1],"http://127.0.0.1:",17)!=0)return 2;
 if(curl_global_init(CURL_GLOBAL_DEFAULT)!=CURLE_OK)return 3;
 CURL* curl=curl_easy_init();if(!curl)return 4;
 curl_easy_setopt(curl,CURLOPT_URL,argv[1]);
 curl_easy_setopt(curl,CURLOPT_WRITEFUNCTION,discard);
 curl_easy_setopt(curl,CURLOPT_CONNECTTIMEOUT,2L);
 curl_easy_setopt(curl,CURLOPT_TIMEOUT,3L);
 for(int i=0;i<20;++i){const auto result=curl_easy_perform(curl);if(result!=CURLE_OK){std::fprintf(stderr,"curl error=%d\n",(int)result);return 5;}}
 curl_easy_cleanup(curl);curl_global_cleanup();std::puts("PASS 20 loopback requests without game or Cocos code");return 0;
}
