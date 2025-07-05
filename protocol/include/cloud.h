#pragma once

#include<vector>
#include"ByteStream.h"
#include"utils.h"
#include"ByteChannel.h"
#include"../../Common/include/Defines.h"
#include"../../Crypto/include/ExpElgamal.h"
#include"../../Crypto/include/Paillier.h"
#include"../../Crypto/include/PaiOptimizer.h"
#include"../../Common/include/prng.h"

namespace CoJoin
{
    class cloud{
        public:
        static cloud* CreateCloud(int numParties, std::vector<EndPoint>& B){ 
            return new cloud(numParties, B);
        }

        ~cloud(){
            delete mPaiOpt;
        }

        void DH_Key_Exchange();

        void ReceiveData();

        void SendEncData();

        void DataJoin();

        void RemoveNonIntersection(std::vector<msg>& m);

        void PrintData(){
            for (int i = 0; i < mNumParties; ++i){
                auto& i_th_party_id_bf = mData[i].first;
                auto& i_th_party_feat_bf = mData[i].second;
                std::cout<<"Party "<<i<<" ID BF: ";
                for (auto &id : i_th_party_id_bf){
                    std::cout<<id<<" ";
                }
                for(int j = 0; j < i_th_party_feat_bf.size(); ++j){
                    std::cout<<"\nParty "<<i<<" Feature BF "<<j<<": ";
                    for (auto &feat : i_th_party_feat_bf[j]){
                        std::cout<<feat<<" ";
                    }
                    std::cout<<std::endl;
                }
            }
        }

        std::vector<std::vector<u32>>& GetFinalShares(){
            return mIntersectionFeatShares;
        }

        private:
        cloud(int numParties, std::vector<EndPoint>& B): mNumParties(numParties), mEndpoint(std::move(B)), mElg(&mECField), mPrng(set_block_from_int(3215)) {
            mData.resize(numParties);
            mPai.KeyGen(mPk, mSk);
            mPaiOpt = PaiOptimizer::CreateOptimizer(&mPk, 3125);
        }       
        std::vector<EndPoint> mEndpoint;
        int mNumParties;
        std::vector<std::pair<std::vector<u32>, std::vector<std::vector<u32>>>> mData;
        ECC_field mECField;
        PaiPriKey mSk;
        PaiPubKey mPk;
        ExpElgamal mElg;
        Paillier mPai;
        PaiOptimizer *mPaiOpt;
        ByteStream mBs;
        std::vector<std::vector<u32>> mIntersectionFeatShares;
        PRNG mPrng;
    };
} // namespace CoJoin
