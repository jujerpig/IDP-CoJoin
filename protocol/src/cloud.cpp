#include <queue>
#include "../include/cloud.h"
#include "../include/utils.h"


namespace CoJoin
{
    void cloud::DH_Key_Exchange(){
        auto &ep_leader = mEndpoint[0];
        for (int i = 1; i < mNumParties; ++i){
            auto &ep = mEndpoint[i];
            auto pkBuf = ep.Recv();
            ep_leader.Send(pkBuf);
            auto pksBuf = ep_leader.Recv();
            ep.Send(pksBuf);
        }
    }

    void cloud::ReceiveData(){
        for(int i = 0; i < mNumParties; ++i){
            auto &ep = mEndpoint[i];
            auto idBfBuf = ep.Recv();
            mBs.Open(idBfBuf.data(), idBfBuf.size());
            mData[i].first.reserve(BF_LENGTH);
            for (int j = 0; j < BF_LENGTH; ++j){
                mData[i].first.push_back(mBs.ReadU32());
            }
            auto &i_th_Party_Shared_Feat_Bfs = mData[i].second;
            auto numBfBuf = ep.Recv();
            mBs.Open(numBfBuf.data(), numBfBuf.size());
            auto numBf = mBs.ReadU32();
            i_th_Party_Shared_Feat_Bfs.resize(numBf);
            for( auto &feat_bf : i_th_Party_Shared_Feat_Bfs){
                feat_bf.reserve(BF_LENGTH);
                auto featBfBuf = ep.Recv();
                mBs.Open(featBfBuf.data(), featBfBuf.size());
                for(int j = 0; j < BF_LENGTH; ++j){
                    feat_bf.push_back(mBs.ReadU32());
                }
            }

        }
    }

    void cloud::SendEncData(){
        auto &ep = mEndpoint[0];
        auto numPartiesBuf = ep.Recv();
        //receive the ids of the parties to join
        mBs.Open(numPartiesBuf.data(), numPartiesBuf.size());
        auto numParties = mBs.ReadU32();
        std::vector<u32> PartyIdx;
        PartyIdx.reserve(numParties);
        for (int i = 0; i < numParties; ++i){
            auto partyIdBuf = ep.Recv();
            mBs.Open(partyIdBuf.data(),partyIdBuf.size());
            PartyIdx.push_back(mBs.ReadU32());
            auto &id = PartyIdx.back();
            std::cout<<"the received id is: "<<id<<std::endl;
            if (id >= mData.size() || id < 0){
                std::cout<<"the received ids is incorrect"<<std::endl;
                return;
            }
        }
        std::cout<<"merge the id bfs of these parties"<<std::endl;
        //merge the id bfs of these parties
        std::vector<u32> mergedBFs;
        mergedBFs.resize(BF_LENGTH, 0);
        for (auto id : PartyIdx){
            auto &i_th_party_id_bf = mData[id].first;
            for (int j = 0; j < BF_LENGTH; ++j){
                mergedBFs[j] += i_th_party_id_bf[j];
            }
        }
        std::cout<<"encrypt the merged id bfs"<<std::endl;
        //encrypt the merged id bfs
        std::vector<BInt> enc_id_bf;
        enc_id_bf.reserve(BF_LENGTH);
        for (int i = 0; i < BF_LENGTH; ++i){
            enc_id_bf.push_back(mPai.Enc(BInt(mergedBFs[i]), mPaiOpt));
        }
        std::vector<u8> sendBuf(BF_LENGTH * PAILLIER_FE_BYTE_LEN, 0);
        mBs.Open(sendBuf.data(), sendBuf.size());
        for (auto &cyp : enc_id_bf){
            mBs.WritePaiCyp(cyp);
        }
        mBs.Open(sendBuf.data(), sendBuf.size());
        ep.Send(sendBuf);
        u32 numFeatBFs = 0;
        std::cout<<"send the number of feature bfs"<<std::endl;
        //send the number of feature bfs
        PartyIdx.push_back(0); // add the party0 itself
        for (auto &id : PartyIdx){
            auto &i_th_party_feat_bfs = mData[id].second;
            numFeatBFs += i_th_party_feat_bfs.size();
        }
        send_u32(ep, numFeatBFs);
        std::cout<<"encrypt feature bfs"<<std::endl;
        //encrypt feature bfs
        for (auto &id : PartyIdx){
            auto &i_th_party_feat_bfs = mData[id].second;
            for (auto &feat_bf : i_th_party_feat_bfs){
                std::vector<u8> featBfBuf(feat_bf.size() * PAILLIER_FE_BYTE_LEN, 0);
                mBs.Open(featBfBuf.data(), featBfBuf.size());
                for (auto &feat : feat_bf){
                    auto BintFeat = BInt(feat);
                    //std::cout<<"the Bintfeat bytelen is: "<<BintFeat.GetByteLen()<<std::endl;
                    auto cyp = mPai.Enc(BInt(feat), mPaiOpt);
                    //std::cout<<"the cyp bytelen is: "<<cyp.GetByteLen()<<std::endl;
                    mBs.WritePaiCyp(cyp);
                }
                ep.Send(featBfBuf);
            }
        }
        std::cout<<"cloud finish  send encdata..."<<std::endl;
    }

    //TODO: 1. recive msg_num and msg 2. decrypt msg and remove the non-intersecion 3. decrypt shares
    void cloud::DataJoin(){
        std::cout<<"cloud start data join"<<std::endl;
        auto & ep = mEndpoint[0];
        auto numInputIdsBuf = ep.Recv();
        
        mBs.Open(numInputIdsBuf.data(), numInputIdsBuf.size());
        auto numInputIds = mBs.ReadU32();
        std::cout<<"cloud received numInputIds: "<<numInputIds<<std::endl;
        mIntersectionFeatShares.reserve(numInputIds);
        std::cout<<"cloud start removing non intersection: "<<std::endl;
        for (int i = 0; i < numInputIds; ++i){
            std::cout<<"cloud waits for the msgBug..."<<std::endl;
            auto msgBuf = ep.Recv();
            std::cout<<"cloud received msgBuf: "<<std::endl;
            mBs.Open(msgBuf.data(), msgBuf.size());
            std::cout<<"msgbuf size is: "<<msgBuf.size()<<std::endl;
            auto encIntersectionInfo = mBs.ReadPaiCyp();
            //std::cout<<"cloud encIntersectionInfo is: ";
            //encIntersectionInfo.PrintHex();
            //std::cout<<"is intersection?: "<<mPai.DecIsZero(encIntersectionInfo, mSk)<<std::endl;
            std::queue<std::vector<u8>> sendQue;
            if (mPai.DecIsZero(encIntersectionInfo, mSk)){
                std::cout<<"this is an intersection, compute shares..."<<std::endl;
                auto numSharePairs = mBs.ReadU32();
                std::vector<u32> intersectionShares;
                std::vector<u8> sendBuf;
                intersectionShares.reserve(numSharePairs);
                sendBuf.resize(PAILLIER_FE_BYTE_LEN * numSharePairs, 0);
                std::cout<<"send enc shares..."<<std::endl;
                ByteStream bs(sendBuf.data(),sendBuf.size());
                for (int j = 0; j < numSharePairs; ++j){
                    auto enc_shar1 = mBs.ReadPaiCyp();
                    auto enc_shar2 = mBs.ReadPaiCyp();
                    std::cout<<"dec shares..."<<std::endl;
                    auto shar2= mPai.Dec(enc_shar2, mSk);
                    auto r = mPrng.GetU32();
                    auto neg_r = Z_2_32 -r;
                    enc_shar1 *= mPk.g.powm(BInt(r), mPk.n2);
                    enc_shar1 %= mPk.n2;
                    auto u32Shar2 = BInt2U32(shar2);
                    intersectionShares.push_back(u32Shar2 + neg_r);
                    //intersectionShares.push_back(u32Shar2);
                    bs.WritePaiCyp(enc_shar1);
                }
                mIntersectionFeatShares.push_back(intersectionShares);
                sendQue.push(std::move(sendBuf));
                std::cout<<"cloud finish data join "<<std::endl;
            }
            send_u32(ep, sendQue.size());
            while (!sendQue.empty()){
                ep.Send(sendQue.front());
                sendQue.pop();
            }
        }
    }
} // namespace CoJoin
