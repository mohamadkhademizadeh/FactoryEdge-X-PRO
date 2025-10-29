#pragma once
#include <string>
namespace mq {
  bool start(const std::string& uri){ (void)uri; return true; }
  void pub(const std::string& topic, const std::string& payload){ (void)topic; (void)payload; }
}
