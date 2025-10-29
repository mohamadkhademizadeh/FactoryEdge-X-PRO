#pragma once
#include <string>
#include <sstream>
#include <iomanip>
template<typename T> inline std::string to_json(const T&){ return "{}"; }
inline std::string json_kv(const std::string& k, const std::string& v, bool last=false){
  std::ostringstream o; o<<"\"" << k << "\":\"" << v << "\""; if(!last) o<<","; return o.str();
}
