#include <unity.h>
#include "components/dsp/features.hpp"
void test_rms(){ std::vector<float> v(10,1.0f); TEST_ASSERT_FLOAT_WITHIN(1e-3, 1.0f, rms(v)); }
int main(int, char**){ UNITY_BEGIN(); RUN_TEST(test_rms); return UNITY_END(); }
