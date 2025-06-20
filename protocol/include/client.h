#pragma once
#include"../../Common/include/Defines.h"
#include"../../Crypto/include/Paillier.h"
#include"../../Crypto/include/ExpElgamal.h"
#include<vector>
#include"ByteChannel.h"
#include"../../Common/include/Time.h"
#include<unordered_map>
#include"../../Common/include/AES.h"

namespace CoJoin
{   class EC_point;
    class sslBN;
    class Client{
        public:
        static Client* CreateClient(const std::vector<block*>&IDs, const std::vector<std::vector<u32*>>&feat, int numPriSeeds, bool is_leader){
            if(IDs.size() <= 0 || feat.size() < 0 || numPriSeeds < 8){
                return nullptr;
            }
            return new Client(IDs, feat, numPriSeeds, is_leader);
        }
        
        void GenInitPara();// generate pk and sk for paillier cryptosystem, pk sk for ExpElgamal, and  pk sk for DH keyexchange

        std::vector<EC_point> DH_Key_Exchange(EndPoint &A, const int& numParties);

        std::unordered_map<int,std::vector<block>>& GetID2PriSeedsMap(){
            return mIDs2MapSeeds;
        }

        std::unordered_map<int,block>& GetID2ShrSeedsMap(){
            return mIDs2SharingSeeds;
        }

        void GenPriSeedsForIDs(std::vector<EC_point> &DHkeys);
        void GenPBF_ForIDs();
        void GenGPBF_ForFeat();
        void ConstMsg();
        void DataJoin();
        void ExecProtocol(EndPoint &A);

        ~Client(){
            delete mPk;
            delete mSk;

            delete mElg;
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
        Client(const std::vector<block*>&IDs, const std::vector<std::vector<u32*>>&feat, int numPriSeeds, bool is_leader):mLeader(is_leader), mNumPriSeeds(numPriSeeds) {          
            mInputIDs.assign(IDs.begin(),IDs.end());
            mFeatures.assign(feat.begin(),feat.end()); 
        }
        int mNumPriSeeds;
        std::unordered_map<int,std::vector<block>> mIDs2MapSeeds;
        std::unordered_map<int,block> mIDs2SharingSeeds;
        ECC_field mECField;
        PaiPubKey* mPk;
        PaiPriKey* mSk;
        ExpElgamal* mElg;
        Paillier mPai;
        std::vector<block*> mInputIDs;
        std::vector<std::vector<u32*>> mFeatures;
        bool mLeader;
        Time mTimer;
        AES mAES;
    };
} // namespace CoJoin
