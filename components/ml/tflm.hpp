#pragma once
#include <vector>
class TinyAE {
public:
  bool init(){ ready=true; return true; }
  float score(const std::vector<float>& f){
    if(!ready) return 0.0f;
    float s=0.0f; for(float v: f) s += v;
    return s/(s+20.0f);
  }
private: bool ready=false;
};
