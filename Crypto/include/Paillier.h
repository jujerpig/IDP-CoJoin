#pragma once
#include"crypInt.h"
#include"../../Common/include/BInt.h"
#include<time.h>
#include<vector>
namespace CoJoin
{
    class PaiOptimizer;
    struct PaiPriKey{
        crypInt *n, *p, *q, *g, *lambda;
        PaiPriKey(){
            n = new BInt();
            p = new BInt();
            q = new BInt();
            g = new BInt();
            lambda = new BInt();
        }
        ~PaiPriKey(){
            delete n;
            delete p;
            delete q;
            delete g;
            delete lambda;
        }
    };
    struct PaiPubKey
    {
        crypInt *n, *g, *n2;
        PaiPubKey(){
            n = new BInt();
            g = new BInt();
            n2 = new BInt();
        }
        ~PaiPubKey(){
            delete n;
            delete g;
            delete n2;
        }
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

        std::unique_ptr<crypInt> GetRandUnderN(crypInt *n){
            if(n->GetType()!=IntType::MPZ_CLASS|| !n){
                return nullptr;
            }
            BInt * nb = (BInt*)n;
            return std::make_unique<BInt>(mRand_->get_z_range(nb->GetOriginal()));
        }

        std::unique_ptr<crypInt> GetRandUnderBits(int bits){
            if(bits<0 || bits>4096){
                return nullptr;
            }
            return std::make_unique<BInt>(mRand_->get_z_bits(bits));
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
        void KeyGen(PaiPubKey* pubKey, PaiPriKey* PriKey);
        std::unique_ptr<crypInt> Enc(crypInt * pla, PaiPubKey *pubKey, Rand * rand, PaiOptimizer* opt);
        std::unique_ptr<crypInt> Dec(crypInt * cyp, PaiPriKey *priKey, Rand * rand);
        std::unique_ptr<crypInt> HomAdd(crypInt * cyp, crypInt *num, PaiPubKey *pubKey, Rand *rand, PaiOptimizer* opt);
        void RefreshCyp(crypInt * cyp, Rand *rand);
        private:
        Rand *mRand_;
    };




} // namespace CoJoin
