#pragma once
#include"../../Common/include/Defines.h"
#include"../../Crypto/include/Paillier.h"
#include"../../Crypto/include/ExpElgamal.h"
#include<vector>

namespace CoJoin
{    
    class Client{
        public:
        Client(int numInpIds, int numFeatDim, bool is_leader):mLeader(is_leader){
            mInputIDs.resize(numInpIds);
            mFeatures.resize(numFeatDim);
            for(int i=0; i<numFeatDim; ++i){
                mFeatures[i].resize(numInpIds);
            }
            mPk = new PaiPubKey;
            mSk = new PaiPriKey;
        }
        void execProtocol(){

        }
        ~Client(){
            delete mPk;
            delete mSk;
            for (auto ptr : mInputIDs) {
                delete ptr;
            }
            for (auto& vec : mFeatures) {
                for (auto ptr : vec) {
                    delete ptr;
                }
                vec.clear();
            }
        }
        private:
        PaiPubKey* mPk;
        PaiPriKey* mSk;
        Paillier mPai;
        ExpElgamal mElg;
        std::vector<block *> mInputIDs;
        std::vector<std::vector<u32*>> mFeatures;
        bool mLeader;
    };
} // namespace CoJoin
