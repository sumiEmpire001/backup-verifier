#include "backup_verifier/manifest_guard.hpp"
#include <cassert>
int main(){using namespace backup_verifier;
 const char* hash="0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
 assert(safe_relative_path("folder/file.bin"));assert(!safe_relative_path("../secret"));assert(!safe_relative_path("a/../secret"));assert(!safe_relative_path("/root"));assert(!safe_relative_path("C:/root"));assert(!safe_relative_path("a//b"));assert(!safe_relative_path("a/"));
 assert(valid_sha256(hash));assert(!valid_sha256("xyz"));
 FileRecord good={"data/a.bin",1024,hash};assert(valid_record(good,1024));assert(!valid_record(good,1000));
 FileRecord bad={"../../etc/passwd",1,hash};assert(!valid_record(bad,10));return 0;}