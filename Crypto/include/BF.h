#pragma once
#include <vector>
#include "../../Common/include/Defines.h"
#include "crypInt.h"
#include "../../Common/include/prng.h"
#include "../../Common/include/AES.h"

namespace CoJoin
{
    class BloomFilter{
        public:
        BloomFilter(int size):mLength_(size),mPrng_(set_block_from_int(32141)){
            mBF_.resize(size,0);
            mAES_.setKey(mPrng_.GetBlock());
        };
        ~BloomFilter(){};
        
        u32& operator[](size_t idx){
            return mBF_.at(idx);
        }
        bool insertItems(const std::vector<std::vector<block>>&hashs, const std::vector<u32>& targetVal);
        bool insertItem(const std::vector<block>&hashs, const u32& targetVal);
        size_t hashQueryPos(const block& item);
        u32 queryVal(const std::vector<block>&hashs);
        void fillEmptyBin();
        private:
        std::vector<u32> mBF_;
        u64 mLength_;
        PRNG mPrng_;
        AES mAES_;
    };
} // namespace CoJoin
