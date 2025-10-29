#pragma once
#include <vector>
class I2S {
public:
  bool init(int ws,int sck,int sd){ (void)ws;(void)sck;(void)sd; return true; }
  std::vector<float> read(size_t N){ return std::vector<float>(N,0.0f); }
};
