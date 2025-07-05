#pragma once
#include<vector>
#include<memory>
#include"../../Common/include/BInt.h"
namespace CoJoin
{   class crypInt;
    class Rand;
    struct  PaiPubKey;
    class PRNG;
    class PaiOptimizer{
        public:
        ~PaiOptimizer(){delete mRand_; delete mPrng_;};

        static PaiOptimizer* CreateOptimizer(PaiPubKey *pk, int seed);

        BInt EncMsg(const BInt &msg);

        BInt GenNoise();

        BInt Compute_gm(const BInt& msg);

        PaiPubKey* GetPubKey(){
            return mPaiPubKey_;
        }

        private:
        PaiOptimizer(){};
        PaiPubKey *mPaiPubKey_;
        Rand *mRand_;
        PRNG *mPrng_;
        std::vector<BInt> mEncPreCompTab_g216;
        std::vector<BInt > mEncPreCompTab_g;
        std::vector<BInt > mNoiPreCompTab;
    };
} // namespace CoJoin
