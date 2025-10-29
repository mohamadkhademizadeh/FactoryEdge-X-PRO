#pragma once
#include <string>
namespace fs {
  bool mount(){return true;}
  bool write(const std::string& path, const std::string& data){ (void)path; (void)data; return true; }
  std::string read(const std::string& path){ (void)path; return "{}"; }
}
