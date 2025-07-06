#include<iostream>
#include"Common/include/AES.h"
#include"Common/include/prng.h"
#include<iomanip>
#include"Common/include/BInt.h"
#include"Common/include/Time.h"
#include"Common/include/sslBn.h"
#include"Crypto/include/crypInt.h"
#include<memory>
#include<vector>
#include"Crypto/include/BF.h"
#include"Crypto/include/ExpElgamal.h"
#include"Crypto/include/Paillier.h"
#include"Crypto/include/PaiOptimizer.h"
#include"Common/include/MatrixView.h"
#include"protocol/include/ByteChannel.h"
#include<thread>
#include<functional>
#include"protocol/include/client.h"
#include"protocol/include/cloud.h"
using namespace std;
using namespace CoJoin;

int main(){
    int bfLen = 100000;
    ECC_field field;
    PRNG prng(set_block_from_int(51256));
    cout<<"-------Generate Input-------"<<endl;
    std::vector<u32> data(bfLen);
    for (int i = 0; i < bfLen; ++i){
        data[i] = prng.GetU32();
    }
    cout<<"-------Elgamal encryption-------"<<endl;
    Time timer1;
    ExpElgamal elg(&field);
    timer1.setTimePoint("start elgamal encryption");
    for (auto &v : data){
        elg.Elg_exp_enc(sslBN(v));
    }
    timer1.setTimePoint("end elgamal encryption");

    cout<<"-------Paillier encryption-------"<<endl;
    Paillier pai;
    PaiPriKey sk;
    PaiPubKey pk;
    pai.KeyGen(pk, sk);
    auto paiOpt = PaiOptimizer::CreateOptimizer(&pk, 25125);
    Time timer2;
    timer2.setTimePoint("start paillier encryption");
    for (auto &v : data){
        pai.Enc(BInt(v), paiOpt);
    }
    timer2.setTimePoint("end paillier encryption");

    cout<<timer1;
    cout<<timer2;
}