#include"../include/PaiOptimizer.h"
#include"../include/Paillier.h"
#include"../../Common/include/Defines.h"
#include"../../Common/include/BInt.h"
#include<memory>
#include"../../Common/include/prng.h"
#include"../../Common/include/utils.h"
#include<iostream>
namespace CoJoin
{
    PaiOptimizer* PaiOptimizer::CreateOptimizer(PaiPubKey *other,int seed){
       PaiOptimizer* opt = new PaiOptimizer();
       opt->mPaiPubKey_ = other;
       opt->mRand_ = new Rand;
       opt->mPrng_ = new PRNG(set_block_from_int(seed));
       opt->mEncPreCompTab_g.resize(MAX_MSG_SIZE);
       opt->mEncPreCompTab_g216.resize(MAX_MSG_SIZE);
       opt->mNoiPreCompTab.resize(MAX_NOISE_NUM);
       BInt& g = other->g;
       BInt& n = other->n;
       BInt& n2 = other->n2;
       auto g_216 = g.powm(BInt(65536),n2); 
       auto gn = g.powm(n,n2);
       //std::cout<<"create optimizer table..."<<std::endl;
       for (int i=0; i<MAX_MSG_SIZE;++i){
            opt->mEncPreCompTab_g[i] = g.powm(BInt(i),n2);
            opt->mEncPreCompTab_g216[i] = g_216.powm(BInt(i),n2);     
       }
       //std::cout<<"create noise table..."<<std::endl;
       for (int i = 0; i < MAX_NOISE_NUM; ++i){
         opt->mNoiPreCompTab[i] = gn.powm(opt->mRand_->GetRandUnderBits(100), n2);
       }
       //std::cout<<"created noise table..."<<std::endl;
       return opt;
    }
    
    BInt PaiOptimizer::Compute_gm(const BInt& msg){
        std::vector<u8> bytes = msg.export_to_bytes();
        int len = bytes.size();
        if(len > MAX_MSG_BIT_LEN / 8){
            std::cout<<"the length of the msg is not 32 bits"<<std::endl;
            return BInt(0);
        }
        u32 m = 0;
        for(size_t i = 0; i < bytes.size(); ++i) {
            m |= (static_cast<u32>(bytes[i]) << (8*i));
            // 假设bytes[0]是最高位，否则去掉reverse
        }
        size_t idx1 = (m>>16);
        size_t idx2 = (m&(0xffff));
        BInt part1 =  mEncPreCompTab_g216[idx1];
        BInt part2 =  mEncPreCompTab_g[idx2];
        return (part1 * part2) % mPaiPubKey_->n2 ;
    }

    BInt PaiOptimizer::EncMsg(const BInt& msg){
        return  (Compute_gm(msg) * (GenNoise()))% mPaiPubKey_->n2;
    }
   

    BInt PaiOptimizer::GenNoise(){
       BInt  tmp(1);
        for (int i=0; i<NUM_CHOICE_NOISE; ++i){
            int idx = mPrng_->GetU8()<< 8 | mPrng_->GetU8();
            if(idx<0 || idx>= MAX_NOISE_NUM){
                continue;
            }
            tmp *= mNoiPreCompTab[idx];
            tmp %= mPaiPubKey_->n2;
        }
       return tmp;       
    }
} // namespace CoJoin
