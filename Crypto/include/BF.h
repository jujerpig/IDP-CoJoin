#pragma once
#include <vector>
#include <iostream>
#include "crypInt.h"
#include "../../Common/include/Defines.h"
#include "../../Common/include/prng.h"
#include "../../Common/include/AES.h"
#include "../../Common/include/utils.h"

namespace CoJoin
{   
    class BloomFilter{
        public:
        BloomFilter(int size):mLength_(size),mPrng_(set_block_from_int(32141 + rand())){
            mBF_.resize(size,0);
            mAES_.setKey(mPrng_.GetBlock());
        };
        BloomFilter(int size, int seed):mLength_(size),mPrng_(set_block_from_int(seed)){
            mBF_.resize(size,0);
            mAES_.setKey(mPrng_.GetBlock());
        };
        ~BloomFilter(){};
        
        u32& operator[](size_t idx){
            return mBF_.at(idx);
        }

        std::vector<u32> &GetBF(){
            return mBF_;
        }

        void Print(){
            for(auto &v : mBF_){
                std::cout<<v<<' ';
            }
            std::cout<<std::endl;
        }

        bool insertItems(const std::vector<std::vector<block>>&hashs, const std::vector<u32>& targetVal);

        bool insertItem(const std::vector<block>&hashs, const u32& targetVal);

        size_t hashQueryPos(const block& item);

        u32 queryVal(const std::vector<block>&hashs);

        void fillEmptyBin();

        void PrintInsertPath(){
            for (auto &idx :  mInsertPath) {
                std::cout<< idx.first << ":"<<idx.second<<" ";
            }
            std::cout<<std::endl;
        }
        private:
        std::vector<std::pair<u32,u32>> mInsertPath;
        std::vector<u32> mBF_;
        u64 mLength_;
        PRNG mPrng_;
        AES mAES_;
    };
} // namespace CoJoin
