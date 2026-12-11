#include "../../Classes/ProfilePicturePolicy.h"
#include <cassert>
int main(){using ProfilePicturePolicy::allowed;
 assert(allowed("https://lh3.googleusercontent.com/a/photo=s96-c"));
 assert(allowed("https://LH4.googleusercontent.com:443/photo"));
 for(const auto& s:{"","http://lh3.googleusercontent.com/a","https://googleusercontent.com.invalid.test/a","https://evilgoogleusercontent.com/a","https://127.0.0.1/a","https://lh3.googleusercontent.com:8443/a","https://user:pass@lh3.googleusercontent.com/a","file:///tmp/photo","data:image/png;base64,a","https://lh3.googleusercontent.com/a#fragment","https://lh3.googleusercontent.com/a\nX: hi","https://lh3.googleusercontent.com\\@invalid.test/a"})assert(!allowed(s));
 assert(!allowed(std::string(2049,'a')));
}
