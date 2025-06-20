#include"../include/client.h"
#include"../../Crypto/include/Paillier.h"
#include"../../Crypto/include/ECC_point.h"
#include"../../Common/include/sslBn.h"
#include"../../Common/include/BitView.h"
#include<iostream>
#include"../../Common/include/utils.h"
#include<time.h>
namespace CoJoin
{   
    void Client::GenInitPara(){
        mElg = new ExpElgamal(&mECField);
        mSk = new PaiPriKey;
        mPk = new PaiPubKey;
        mPai.KeyGen(*mPk, *mSk);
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
            for(int i = 0; i < totalDHIns; ++i){
                prikeys.push_back(mECField.Get_rnd_num());
            }
            for(int i = 0; i < numParties; ++i){
                std::vector<u8> sendBuf(totalDHIns * mECField.GetExportByteLen());
                auto recvBuf = A.Recv();
                EC_point recvPk(&mECField);
                recvPk.import_from_bytes(recvBuf.data(), mECField.GetExportByteLen());
                int p = 0, stride = mECField.GetExportByteLen();
                for(auto &sk : prikeys){
                    auto pk = recvPk * sk;
                    pk.export_to_bytes(sendBuf.data()+p, stride);
                    p += stride;
                }
                std::cout<<" leader send data..."<<std::endl;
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
        for(int i = 128; i < DHkeys.size(); ++i){
            auto bytes = DHkeys[i].export_to_bytes();
            //PrintHexBlock(*((block*)(bytes.data())));
            extraSeeds.push_back(*((block*)(bytes.data())));       
        }
        if(!mLeader){
            for(int i=0;i<50;++i){

            }
        }
        for(int idx = 0; idx < mInputIDs.size(); ++idx){   
            mIDs2MapSeeds.insert({idx,{}});
            BitView<block> bitView(mInputIDs[idx]);
            EC_point final(&mECField);
            for(int i = 0; i < bitView.size(); ++i){
                if(bitView[i]){
                    final +=  DHkeys[i];
                }
            }
            auto bytes = final.export_to_bytes();
            block aesKey = *((block*) bytes.data());
            mAES.setKey(aesKey);
            for(int i = 0; i < extraSeeds.size(); ++i){
                if(i != extraSeeds.size()-1){
                    //std::cout<<i<<": ";
                    //PrintHexBlock(mAES.ecbEncBlock(extraSeeds[i]));
                    mIDs2MapSeeds[idx].push_back( mAES.ecbEncBlock(extraSeeds[i]));
                }else{
                    mIDs2SharingSeeds.insert({idx,mAES.ecbDecBlock(extraSeeds[i])});
                }
            }    
        }
    }

    void Client::ExecProtocol(EndPoint &A){

    }
} // namespace CoJoin
