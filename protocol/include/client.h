#pragma once
#include<vector>
#include<unordered_map>
#include"ByteChannel.h"
#include"../../Crypto/include/Paillier.h"
#include"../../Crypto/include/ExpElgamal.h"
#include"../../Crypto/include/PaiOptimizer.h"
#include"../../Common/include/Defines.h"
#include"../../Common/include/Time.h"
#include"../../Common/include/AES.h"
#include"../../Common/include/prng.h"


namespace CoJoin
{   class EC_point;
    class sslBN;
    class BloomFilter;
    
    class Client{
        public:
        static Client* 

        CreateClient(const std::vector<block>&IDs, 
            const std::vector<std::vector<u32>>&feat, int numPriSeeds, 
            bool is_leader, EndPoint& A){
            if(IDs.size() <= 0 || feat.size() < 0 || numPriSeeds < 8){
                return nullptr;
            }
            return new Client(IDs, feat, numPriSeeds, is_leader, A);
        }
        
        void GenInitPara();// generate pk and sk for paillier cryptosystem, pk sk for ExpElgamal, and  pk sk for DH keyexchange

        void GenPriSeedsForIDs(std::vector<EC_point> &DHkeys);

        void GenPBF_ForIDs();

        void GenGPBF_ForFeat();

        std::vector<EC_point> DH_Key_Exchange(EndPoint &A, const int& numParties);

        void Outsource_ID_BF();

        void Outsource_Feat_BFs();

        void ConstMsg(std::vector<std::pair<EC_point, EC_point>>& id_bf, std::vector<std::vector<BInt>> feat_bfs);

        void DecJoinedData(std::vector<BInt>& enc_feats);

        void DataJoin(std::vector<u32>PartyIdx);

        void Initialization(int numParties);
        
        EndPoint& GetEndPoint(){
            return mEndPoint;
        }

        std::unordered_map<int,std::vector<block>>& GetID2PriSeedsMap(){
            return mIDs2MapSeeds;
        }

        std::unordered_map<int,block>& GetID2ShrSeedsMap(){
            return mIDs2SharingSeeds;
        }

        BloomFilter * GetIdBF(){
            return mIdBF;
        }

        std::vector<BloomFilter*>& GetFeatBFs(){
            return mFeatBF;
        }
       
        std::vector<std::vector<block>> GetHashsID(){
            return mHashsID;
        }

        void PrintIDBf(){
            mIdBF->Print();
        }

        void PrintFeatBf(){
            for(auto bf : mFeatBF){
                bf->Print();
            }
        }
        ~Client(){
            delete mIdBF;
            delete mElg;
            delete mPk;
            delete mSk;
            delete mPaiOpt;
            for(auto& bf : mFeatBF){
                delete bf;
            }
        }
        ExpElgamal* mElg;
        private:
        Client(const std::vector<block>&IDs, const std::vector<std::vector<u32>>&feat, 
            int numPriSeeds, 
            bool is_leader, EndPoint& A):mLeader(is_leader), mNumPriSeeds(numPriSeeds), mEndPoint(std::move(A)), mPrng(set_block_from_int(5125)) {          
            mInputIDs = std::move(IDs);
            mFeatures = std::move(feat);
        }
        EndPoint mEndPoint;
        int mNumPriSeeds;
        std::unordered_map<int,std::vector<block>> mIDs2MapSeeds;
        std::unordered_map<int,block> mIDs2SharingSeeds;
        std::vector<std::vector<block>> mHashsID;
        ECC_field mECField;
        PaiPubKey* mPk;
        PaiPriKey* mSk;
        
        Paillier mPai;
        PaiOptimizer *mPaiOpt;
        std::vector<block> mInputIDs;
        std::vector<std::vector<u32>> mFeatures;
        BloomFilter *mIdBF;
        std::vector<BloomFilter*>mFeatBF;
        bool mLeader;
        Time mTimer;
        AES mAES;
        PRNG mPrng;
    };
} // namespace CoJoin
