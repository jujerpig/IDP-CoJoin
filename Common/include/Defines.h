#pragma once
#include <emmintrin.h>
#include<wmmintrin.h>
#include<cinttypes>

namespace CoJoin{
typedef  __m128i block;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef __uint128_t u128;
inline block set_block_from_int(const int &v){
    return _mm_cvtsi32_si128(v);
}
}