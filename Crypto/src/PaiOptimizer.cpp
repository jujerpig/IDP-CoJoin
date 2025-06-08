#include"../include/PaiOptimizer.h"
#include"../include/Paillier.h"
#include"../../Common/include/Defines.h"
#include"../../Common/include/BInt.h"
#include<memory>
#include"../../Common/include/prng.h"
#include"../../Common/include/utils.h"
namespace CoJoin
{
    PaiOptimizer* PaiOptimizer::CreateOptimizer(PaiPubKey *other,int seed){
       PaiOptimizer* opt = new PaiOptimizer();
       opt->mPaiPubKey_ = other;
       opt->mRand_ = new Rand();
       opt->mPrng_ = new PRNG(set_block_from_int(seed));
       opt->mEncPreCompTab_g.resize(MAX_MSG_SIZE);
       opt->mEncPreCompTab_g216.resize(MAX_MSG_SIZE);
       opt->mNoiPreCompTab.resize(MAX_NOISE_NUM);
       crypInt *g = other->g;
       crypInt *n = other->n;
       crypInt *n2 = other->n2;
       auto g_216 = g->powm(BInt(65536),*n2); 
       auto gn = g->powm(*n,*n2);
       for (int i=0; i<MAX_MSG_SIZE;++i){
            opt->mEncPreCompTab_g[i] = g->powm(BInt(i),*n2);
            opt->mEncPreCompTab_g216[i] = g_216->powm(BInt(i),*n2);     
       }
       for (int i = 0; i < MAX_NOISE_NUM; ++i){
         opt->mNoiPreCompTab[i] = gn->powm(*opt->mRand_->GetRandUnderN(n), *n2);
       }
       return opt;
    }
    crypInt* PaiOptimizer::EncMsg(crypInt *msg){
        if(msg->GetType() != IntType::MPZ_CLASS){
            std::cout<<"the type of the msg is not MPZ_CLASS"<<std::endl;
            return nullptr;
        }
        std::vector<u8> bytes = msg->export_to_bytes();
        int len = bytes.size();
        if(len != MAX_MSG_BIT_LEN / 8){
            std::cout<<"the length of the msg is not 32 bits"<<std::endl;
            return nullptr;
        }
        u32 * m =(u32*) bytes.data();
        BInt* part1 = (BInt*) mEncPreCompTab_g216[*m>>16].get();
        BInt* part2 = (BInt*) mEncPreCompTab_g216[*m^(0xffff)].get();
        return new BInt((*part1) * (*part2) * (* ((BInt*) GenNoise()))) ;
    }

    crypInt* PaiOptimizer::GenNoise(){
       BInt * tmp =  new BInt(1);
        for (int i=0; i<NUM_CHOICE_NOISE; ++i){
            int idx = mPrng_->GetU8()<< 8 | mPrng_->GetU8();
            if(idx<0 || idx>= MAX_NOISE_NUM){
                continue;
            }
            *tmp *=  *((BInt*)mNoiPreCompTab[idx].get());
        }
       return tmp;       
    }
    PaiOptimizer::~PaiOptimizer(){
        delete mRand_;
        delete mPrng_;
    }
} // namespace CoJoin
