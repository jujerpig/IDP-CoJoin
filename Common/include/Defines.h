#pragma once
#include <emmintrin.h>
#include<wmmintrin.h>
#include<cinttypes>


namespace CoJoin{
    #define MAX_MSG_SIZE 65536
    #define MAX_MSG_BIT_LEN 32
    #define MAX_NOISE_NUM 65536
    #define MAX_NOISE_NUM_BIT_LEN 16
    #define NUM_CHOICE_NOISE 5
    #define SECURITY_PARAMETER 1024
    #define PAILLIER_FE_BYTE_LEN (SECURITY_PARAMETER / 8 *2)
    #define NUM_INPUT 1000
    #define BF_LENGTH 20
    #define Z_2_32 4294967296
    typedef  __m128i block;
    typedef uint8_t u8;
    typedef uint16_t u16;
    typedef uint32_t u32;
    typedef uint64_t u64;
    typedef __uint128_t u128;
inline block set_block_from_int(const int &v){
    return _mm_cvtsi32_si128(v);
}
inline u32 EXTRACT_FIRST_U32_FROM_BLOCK(const block& b){
    return _mm_cvtsi128_si32(b);;
}



}