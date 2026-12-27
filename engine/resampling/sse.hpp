#pragma once
#include <xmmintrin.h>
// Native 4-float loads and broadcasts for filter8 in the arm64 source.
// GCC vector operations preserve the four independent accumulator lanes.
inline __m128 vdupq_n_f32(float x){return _mm_set1_ps(x);}
inline __m128 vld1q_f32(const float* x){return _mm_loadu_ps(x);}
#include <cstring>
inline __m128 vdup_n_f32(float x){return _mm_set_ps(0,0,x,x);}
inline __m128 vld1_f32(const float* p){__m128 x=_mm_setzero_ps();std::memcpy(&x,p,8);return x;}
inline __m128 vmul_laneq_f32(__m128 x,__m128 w,int n){return _mm_mul_ps(x,_mm_set1_ps(w[n]));}
inline void vst1_f32(float* p,__m128 x){std::memcpy(p,&x,8);}
