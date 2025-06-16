#pragma once
#include"AES.h"
#include<vector>

namespace CoJoin{
    class PRNG
    {
        public:
        //PRNG();
        PRNG(const block & key);
        ~PRNG(){};
        void SetSeed(const block &key);
        block GetBlock();
        u8 GetU8();
        u32 GetU32();
        private:
        void GetU8s(u8 * buf, u64 length);
        void ReFillBuf();
        block mSeed_;
        std::vector<block> mBuffer_,mBlockIndexArray_;
        AES mAES_;
        u32 mByteIndex_;
        u64 mByteCapacity_,mBlockIndex_;
    };
}