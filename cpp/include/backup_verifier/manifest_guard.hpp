#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace backup_verifier {
struct FileRecord { const char* path; std::uint64_t size; const char* sha256; };
inline bool safe_relative_path(const char* p){
 if(!p||!*p||p[0]=='/'||p[0]=='\\\\')return false;
 std::size_t segment=0;
 for(std::size_t i=0;p[i];++i){char c=p[i];if(c=='\\\\')return false;if(c==':')return false;
 if(c=='/'){if(segment==0)return false; if((segment==1&&p[i-1]=='.')||(segment==2&&p[i-1]=='.'&&p[i-2]=='.'))return false;segment=0;}
 else {if(static_cast<unsigned char>(c)<32)return false;++segment;}}
 if(segment==0||(segment==1&&p[std::strlen(p)-1]=='.')||(segment==2&&p[std::strlen(p)-1]=='.'&&p[std::strlen(p)-2]=='.'))return false;
 return true;
}
inline bool valid_sha256(const char* s){if(!s||std::strlen(s)!=64)return false;for(std::size_t i=0;i<64;++i){char c=s[i];if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F')))return false;}return true;}
inline bool valid_record(const FileRecord& r,std::uint64_t max_size){return safe_relative_path(r.path)&&r.size<=max_size&&valid_sha256(r.sha256);}
}