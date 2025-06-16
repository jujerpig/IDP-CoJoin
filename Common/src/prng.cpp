
#include"../include/prng.h"
#include<string.h>
#include<algorithm>

namespace CoJoin{
    #define DEFAULT_BUF_SIZE 64
     const block ZeroBlock = _mm_set_epi64x(0, 0);
    // PRNG::PRNG():mBuffer_(DEFAULT_BUF_SIZE),
    //              mBlockIndex_(0),
    //              mByteIndex_(0),
    //              mByteCapacity_(sizeof(block) * DEFAULT_BUF_SIZE),
    //              mBlockIndexArray_(DEFAULT_BUF_SIZE,ZeroBlock)
    //             {};

    PRNG::PRNG(const block & key):mBuffer_(DEFAULT_BUF_SIZE), 
                     mByteIndex_(0),
                     mBlockIndex_(0),
                     mBlockIndexArray_(DEFAULT_BUF_SIZE,ZeroBlock),
                     mByteCapacity_(sizeof(block) * DEFAULT_BUF_SIZE){

        SetSeed(key);
        ReFillBuf();
        }
    u8 PRNG::GetU8(){
        u8 val=0;
        GetU8s(&val,1);
        return val; 
    }
    u32 PRNG::GetU32(){
        u32 val=0;
        GetU8s((u8*)(&val),4);
        return val;
    }

    void PRNG::GetU8s(u8 * buf, u64 length)
    {
        while(length)
        {
            u64 step = std::min(length, mByteCapacity_-mByteIndex_);
            memcpy(buf,(u8*)(mBuffer_.data()) + mByteIndex_, step);
            buf+=step;
            length-=step;
            mByteIndex_+=step;
            if(mByteIndex_==mByteCapacity_){
                ReFillBuf();
            }
        }
    }

    void PRNG::SetSeed(const block & key)
    {
        mSeed_=key;
        mAES_.setKey(key);
        ReFillBuf();
    }

    void PRNG::ReFillBuf()
    {
        mByteIndex_=0;
        for(int i=0; i<mBlockIndexArray_.size();++i){
            mBlockIndexArray_[i]=_mm_cvtsi64_si128(mBlockIndex_++);
        }     
        for(int i=0;i<mBlockIndexArray_.size();++i){
            mBuffer_[i]=mAES_.ecbEncBlock(mBlockIndexArray_[i]);
        }
    }

    block PRNG::GetBlock()
    {
        block tmpBlock;
        GetU8s((u8 *)(&tmpBlock),16);
        return tmpBlock;
    }
   
}