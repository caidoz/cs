#pragma once
#include <cstddef>
#include <cstring>
namespace NativeUtf8Copy {
// Bound a size_t byte count before converting to the bridge's signed int.
// A clipped localized title must end at a complete UTF-8 code point.
inline int copy(const char* source,char* out,int capacity){
 if(!out||capacity<=0)return 0;
 out[0]=0;if(!source)return 0;
 const std::size_t bytes=std::strlen(source),limit=static_cast<std::size_t>(capacity-1);
 std::size_t count=bytes<limit?bytes:limit;
 if(count<bytes)while(count && (static_cast<unsigned char>(source[count])&0xc0)==0x80)--count;
 std::memcpy(out,source,count);out[count]=0;
 return static_cast<int>(count);
}
}
