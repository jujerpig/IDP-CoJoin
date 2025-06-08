#pragma once
#include<vector>
#include<memory>

namespace CoJoin
{   class crypInt;
    class Rand;
    struct  PaiPubKey;
    class PRNG;
    class PaiOptimizer{
        public:
        static PaiOptimizer* CreateOptimizer(PaiPubKey *other, int seed);
        crypInt* EncMsg(crypInt *msg);
        crypInt* GenNoise();
        private:
        PaiOptimizer(){};
        ~PaiOptimizer();
        PaiPubKey *mPaiPubKey_;
        Rand *mRand_;
        PRNG *mPrng_;
        std::vector<std::unique_ptr<crypInt >> mEncPreCompTab_g216;
        std::vector<std::unique_ptr<crypInt > > mEncPreCompTab_g;
        std::vector<std::unique_ptr<crypInt > > mNoiPreCompTab;
    };
} // namespace CoJoin
