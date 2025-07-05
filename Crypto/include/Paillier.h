#pragma once

#include"../../Common/include/BInt.h"
#include<time.h>
#include<vector>
namespace CoJoin
{
    class PaiOptimizer;
    struct PaiPriKey{
       BInt n, p, q, g, alpha, n2;
    };
    struct PaiPubKey
    {
        BInt n, g, n2;
    };
    

    class Rand{
        public:
        Rand(){
            mRand_ = new gmp_randclass(gmp_randinit_default);
            mRand_->seed(time(NULL));
        }
        Rand(int seed){
            mRand_ = new gmp_randclass(gmp_randinit_default);
            mRand_->seed(seed);
        }
        ~Rand(){
            delete mRand_;
        }

        BInt GetRandUnderN(const BInt& n){
            return BInt(mRand_->get_z_range(n.GetConstOriginal()));
        }

        BInt GetRandUnderBits(int bits){
            return BInt(mRand_->get_z_bits(bits));
        }

        private:
        gmp_randclass *mRand_;
    };

    class Paillier{
        public:
        Paillier() {
            mRand_ = new Rand();
        }  
      
        ~Paillier(){
            delete mRand_;
        }
        void KeyGen(PaiPubKey& pubKey, PaiPriKey& PriKey);
        BInt Enc(const BInt& pla,  PaiOptimizer* opt);
        BInt Dec(const BInt& cyp, PaiPriKey &priKey);
        BInt HomAdd(const BInt& cyp, const BInt& num, PaiOptimizer* opt);
        void RefreshCyp(BInt& cyp, PaiOptimizer* opt);
        bool DecIsZero(const BInt& cyp, PaiPriKey &priKey);
        private:
        Rand *mRand_;
    };




} // namespace CoJoin
