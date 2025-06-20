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
using namespace std;
using namespace CoJoin;

void PrintHexBlock(const  block &val)
{
    u8 * bytePtr=(u8*)(&val);
    for(int i=0;i<16;++i)
    {
        std::cout<<hex<<static_cast<int>(bytePtr[i])<<' ';
    }
    std::cout<<endl;
}

bool is_prime(const BInt & p){
    return mpz_probab_prime_p(p.GetOriginal().get_mpz_t(),25)>0;
}




int main()
{
vector<block>Input1(2);
vector<block>Input2(2);
Input1[0] = set_block_from_int(163634);
Input1[1] = set_block_from_int(17457);
Input2[0] = Input1[0];
Input2[1] = set_block_from_int(6123);
auto leader = Client::CreateClient({&Input1[0],&Input1[1]},{},9,1);
auto party = Client::CreateClient({&Input2[0],&Input2[1]},{},9,0);
ByteChannel chl;
auto A = chl.GetEndPointA();
auto B = chl.GetEndPointB();

function<void()> client1 = [&A,leader](){
    leader->GenInitPara();
    auto keys = leader->DH_Key_Exchange(A,1);
    std::cout<<"leader's key:"<<endl;
    //keys[0].PrintPoint();
    leader->GenPriSeedsForIDs(keys);
};

function<void()> client2 = [&B,&party](){
    party->GenInitPara();
    auto keys = party->DH_Key_Exchange(B,1);
    std::cout<<"party's key:"<<endl;
    //keys[0].PrintPoint();
    party->GenPriSeedsForIDs(keys);
};

thread t1(client1);
thread t2(client2);
t1.join();
t2.join();

auto map1 = leader->GetID2PriSeedsMap();
auto map2 = party->GetID2PriSeedsMap();
for(auto &p : map1){
    //cout<< "leader's map: "<<endl;
    cout<<(int)p.first<<": "<;
    // for(auto &b: p.second){
    //     PrintHexBlock(b);
    // }
} 
for(auto &p : map2){
    //cout<< "party's map: "<<endl;
    cout<<(int)p.first<<": "<<endl;
    // for(auto &b: p.second){
    //     PrintHexBlock(b);
    // }
} 
}

