#include<iostream>
#include<unordered_set>
#include"../../Crypto/include/Paillier.h"
#include"../../Crypto/include/ECC_point.h"
#include"../../Common/include/sslBn.h"
#include"../../Common/include/BitView.h"
#include"../../Common/include/utils.h"
#include"../../Crypto/include/BF.h"
#include"../include/client.h"
#include"../include/engine.h"
#include"../include/utils.h"
namespace CoJoin
{   
    void Client::GenInitPara(){
        mElg = new ExpElgamal(&mECField);
        mSk = new PaiPriKey;
        mPk = new PaiPubKey;
        mPai.KeyGen(*mPk, *mSk);
        mPaiOpt = PaiOptimizer::CreateOptimizer(mPk, 415);
     }
    std::vector<EC_point> Client::DH_Key_Exchange(EndPoint &A, const int& numParties){    
        std::vector<EC_point> keys;
        int totalDHIns = mNumPriSeeds + 128;
        keys.reserve(totalDHIns);
        if(!mLeader){
            sslBN prikey = mECField.Get_rnd_num();
            EC_point pubKey = mECField.GetGenerator() * prikey;
            std::vector<u8> senddata(mECField.GetExportByteLen(),0);
            pubKey.export_to_bytes(senddata.data(), mECField.GetExportByteLen());
            A.Send(senddata);
            auto recvData = A.Recv();
            auto stride = mECField.GetExportByteLen();
            for(int i = 0; i  < recvData.size(); i += stride){
                EC_point p(&mECField);
                p.import_from_bytes(recvData.data()+i, stride);
                p = p / prikey;
                keys.push_back(std::move(p));
            }
        }else{ 
            std::vector<sslBN> prikeys;
            prikeys.reserve(totalDHIns);
            for (int i = 0; i < totalDHIns; ++i){
                prikeys.push_back(mECField.Get_rnd_num());
            }
            for (int i = 0; i < numParties - 1; ++i){
                std::vector<u8> sendBuf(totalDHIns * mECField.GetExportByteLen());
                auto recvBuf = A.Recv();
                EC_point recvPk(&mECField);
                recvPk.import_from_bytes(recvBuf.data(), mECField.GetExportByteLen());
                int p = 0, stride = mECField.GetExportByteLen();
                for(auto &sk : prikeys){
                    //std::cout<<"ec multiplication"<<std::endl;
                    auto pk = recvPk * sk;
                    //std::cout<<"ec multiplication finished"<<std::endl;
                    pk.export_to_bytes(sendBuf.data()+p, stride);
                    p += stride;
                }
                A.Send(sendBuf);
            }
            auto g = mECField.GetGenerator();
            for (int i = 0; i < totalDHIns; ++i){
                keys.push_back(g * prikeys[i]);
            }
        }
        return keys;
    }

    void Client::GenPriSeedsForIDs(std::vector<EC_point> &DHkeys){
        std::vector<block> extraSeeds;
        extraSeeds.reserve(mNumPriSeeds);
        for (int i = 128; i < DHkeys.size(); ++i){
            auto bytes = DHkeys[i].export_to_bytes();
            //PrintHexBlock(*((block*)(bytes.data())));
            extraSeeds.push_back(*((block*)(bytes.data())));       
        }
        for(int idx = 0; idx < mInputIDs.size(); ++idx){   
            mIDs2MapSeeds.insert({idx,{}});
            BitView<block> bitView(&mInputIDs[idx]);
            EC_point final(&mECField);
            for (int i = 0; i < bitView.size(); ++i){
                if (bitView[i]){
                    final +=  DHkeys[i];
                }
            }
            auto bytes = final.export_to_bytes();
            block aesKey = *((block*) bytes.data());
            mAES.setKey(aesKey);
            for (int i = 0; i < extraSeeds.size(); ++i){
                if (i != extraSeeds.size()-1){
                    //std::cout<<i<<": ";
                    //PrintHexBlock(mAES.ecbEncBlock(extraSeeds[i]));
                    mIDs2MapSeeds[idx].push_back( mAES.ecbEncBlock(extraSeeds[i]));
                }else{
                    mIDs2SharingSeeds.insert({idx,mAES.ecbDecBlock(extraSeeds[i])});
                }
            }    
        }
    }
    void Client::GenPBF_ForIDs(){
        mIdBF = new BloomFilter(BF_LENGTH);
        int num_PriSeeds = mNumPriSeeds - 1;
        for (int i = 0; i < mInputIDs.size(); ++i){
            auto &Id = mInputIDs[i];
            std::vector<block> hashs_of_one_id;
            hashs_of_one_id.reserve(num_PriSeeds);
            auto &priSeeds = mIDs2MapSeeds[i];
            for(auto &seeds : priSeeds){
                mAES.setKey(seeds);
                hashs_of_one_id.push_back(mAES.ecbEncBlock(Id));
            }
            mHashsID.push_back(hashs_of_one_id);
        }
        mIdBF->insertItems(mHashsID,std::vector<u32>(mInputIDs.size(), 0));
        //mIdBF->fillEmptyBin();
    }

    void Client::GenGPBF_ForFeat(){
        mFeatBF.reserve(mFeatures[0].size());
        for (int idx = 0; idx < mFeatures[0].size(); ++idx){
            int numIds = mInputIDs.size();
            mFeatBF.push_back(new BloomFilter(BF_LENGTH));
            std::vector<u32> targetVal;
            targetVal.reserve(numIds);
            for (int i = 0; i < numIds; ++i){
                auto& seed = mIDs2SharingSeeds[i];
                auto& id = mInputIDs[i];
                mAES.setKey(seed);
                auto sharing = mAES.ecbEncBlock(id);
                auto& feat = mFeatures[i][idx];
                targetVal.push_back(feat - EXTRACT_FIRST_U32_FROM_BLOCK(sharing));
            }
            mFeatBF.back()->insertItems(mHashsID,targetVal);
            mFeatBF.back()->fillEmptyBin();
        }
    }

    void Client::Outsource_ID_BF(){
        std::vector<u8> SendBuf(BF_LENGTH * 4, 0);
        std::memcpy(SendBuf.data(), mIdBF->GetBF().data(), BF_LENGTH * 4);
        mEndPoint.Send(SendBuf);
    }

    void Client::Outsource_Feat_BFs(){
        size_t numBfs = mFeatBF.size();
        std::vector<u8> buf(sizeof(size_t),0);
        std::memcpy(buf.data(), &numBfs, sizeof(size_t));
        mEndPoint.Send(buf);
        for (auto& bf : mFeatBF){
            std::vector<u8> SendBuf(BF_LENGTH * 4, 0);
            std::memcpy(SendBuf.data(), bf->GetBF().data(), BF_LENGTH * 4);
            mEndPoint.Send(SendBuf);
        }
    }
    
    void Client::ConstMsg(std::vector<BInt>& enc_id_bf, std::vector<std::vector<BInt>> enc_feat_bfs){
        auto numFeat = enc_feat_bfs.size();
        send_u32(mEndPoint, mInputIDs.size());
        for (int i = 0; i < mInputIDs.size(); ++i){    
            auto &hashs_of_one_id = mHashsID[i];
            auto sharingseed = mIDs2SharingSeeds[i];
            mAES.setKey(sharingseed);
            auto share = EXTRACT_FIRST_U32_FROM_BLOCK(mAES.ecbEncBlock(mInputIDs[i]));
            auto enc_share = mPai.Enc(BInt(share), mPaiOpt);
            //send_u32(mEndPoint, numFeat);
            msg m(numFeat);
            std::unordered_set<u32> isVisited;
            for(auto &hash : hashs_of_one_id){
                auto idx = mIdBF->hashQueryPos(hash);
                // std::cout<<"client query val is";
                // enc_id_bf[idx].PrintHex();
                if (isVisited.find(idx) == isVisited.end()) {
                    isVisited.insert(idx);
                    m.enc_query_id *= enc_id_bf[idx];
                    m.enc_query_id %= mPk->n2;
                    for(int j = 0; j < numFeat; ++j){
                        m.enc_query_shares[j].second *= enc_feat_bfs[j][idx];
                        m.enc_query_shares[j].second %= mPk->n2;
                    }
                }
            }
            for(auto &enc_feat : m.enc_query_shares){
                 mPai.RefreshCyp(enc_share, mPaiOpt);
                 enc_feat.first = enc_share;
            }  
            send_msg(mEndPoint, m);
        }

    }

     void Client::DecJoinedData(std::vector<BInt>& enc_feats){
        auto len = enc_feats.size();
        for (auto &enc_feat : enc_feats){
            enc_feat  = mPai.Dec(enc_feat, *mSk);
            enc_feat.PrintHex();
        }
    }

    void Client::Initialization(int numPrties){
        GenInitPara();
        auto sharedKeys = DH_Key_Exchange(mEndPoint, numPrties);
        GenPriSeedsForIDs(sharedKeys);
        GenPBF_ForIDs();
        GenGPBF_ForFeat();
        Outsource_ID_BF();
        Outsource_Feat_BFs();
    }

    void Client::DataJoin(std::vector<u32>PartyIdx){
        u32 len = PartyIdx.size();
        send_u32(mEndPoint, len);
        for(auto & idx : PartyIdx){
            send_u32(mEndPoint, idx);
        }
        auto enc_id_bf_buf = mEndPoint.Recv();
        std::vector<BInt> enc_id_buf;
        enc_id_buf.reserve(BF_LENGTH);
        ByteStream bs(enc_id_bf_buf.data(), enc_id_bf_buf.size());
        for(int i = 0; i < BF_LENGTH; ++i){
            enc_id_buf.push_back(bs.ReadPaiCyp());
        }
        auto numFeatBuf = mEndPoint.Recv();
        bs.Open(numFeatBuf.data(), numFeatBuf.size());
        u32 numFeatBFs = bs.ReadU32();
        std::vector<std::vector<BInt>> enc_feat_bfs(numFeatBFs);
        for(int i = 0; i < numFeatBFs; ++i){
            enc_feat_bfs[i].reserve(BF_LENGTH);
            auto enc_feat_bf_buf = mEndPoint.Recv();
            bs.Open(enc_feat_bf_buf.data(), enc_feat_bf_buf.size());
            for(int j = 0; j < BF_LENGTH; ++j){
                enc_feat_bfs[i].push_back(bs.ReadPaiCyp());
            }
        }
        
        ConstMsg(enc_id_buf, enc_feat_bfs);

        auto numIntersecionBuf = mEndPoint.Recv();
        bs.Open(numIntersecionBuf.data(), numIntersecionBuf.size());
        auto numIntersection = bs.ReadU32();
        std::vector<std::vector<BInt>> encSharedFeat;
        encSharedFeat.reserve(numFeatBFs * numIntersection);
        for (int i = 0; i < numIntersection; ++i){
            auto encSharedFeatsBuf = mEndPoint.Recv();
            bs.Open(encSharedFeatsBuf.data(), encSharedFeatsBuf.size());
            std::vector<u32> tmp;
            tmp.reserve(numFeatBFs);
            for(int j = 0; j < numFeatBFs; ++j){
                auto cyp = bs.ReadPaiCyp();
                tmp.push_back(BInt2U32(mPai.Dec(cyp, *mSk)));
            } 
            mIntersectionFeatShares.push_back(tmp);
        }
    }
} // namespace CoJoin
