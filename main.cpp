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

// void PrintHexBlock(const  block &val)
// {
//     u8 * bytePtr=(u8*)(&val);
//     for(int i=0;i<16;++i)
//     {
//         std::cout<<hex<<static_cast<int>(bytePtr[i])<<' ';
//     }
//     std::cout<<endl;
// }

bool is_prime(const BInt & p){
    return mpz_probab_prime_p(p.GetOriginal().get_mpz_t(),25)>0;
}

void RecoverShares(std::vector<std::vector<u32>> &sharV1, std::vector<std::vector<u32>> &sharV2) {
    for (int i = 0; i < sharV1.size(); ++i){
        cout<<"---the "<< i <<"-th intersection feature data---"<<endl;
        for (int j = 0; j < sharV1[0].size(); ++j){
            auto shar = sharV1[i][j] + sharV2[i][j];
            cout<< shar<<" ";
        }
        std::cout<<std::endl;
    }
}


int main()
{
ECC_field field;
std::cout<<"Paillier fe byte len is: "<<PAILLIER_FE_BYTE_LEN<<std::endl;
vector<block>Input1(2);
vector<block>Input2(2);
vector<block>Input3(4);
Input1[0] = set_block_from_int(163634);
Input1[1] = set_block_from_int(17457);
Input2[1] = Input1[0];
Input2[0] = set_block_from_int(6123);
Input3[0] = Input1[0];
Input3[1] = Input2[1];
Input3[2] = set_block_from_int(612523);
Input3[3] = set_block_from_int(612153);
vector<vector<u32>>InpFeat1 = {{2},{3}};
vector<vector<u32>>InpFeat2 = {{4},{5}};
vector<vector<u32>>InpFeat3 = {{7,12},{72,21},{36,62},{64,38}};
ByteChannel cli1_2_cloud, cli2_2_cloud, cli3_2_cloud;
auto cli1_2_cloud_A = cli1_2_cloud.GetEndPointA();
auto cli1_2_cloud_B = cli1_2_cloud.GetEndPointB();
auto cli2_2_cloud_A = cli2_2_cloud.GetEndPointA();
auto cli2_2_cloud_B = cli2_2_cloud.GetEndPointB();
auto cli3_2_cloud_A = cli3_2_cloud.GetEndPointA();
auto cli3_2_cloud_B = cli3_2_cloud.GetEndPointB();
auto client1 = Client::CreateClient(Input1, InpFeat1, 8, 1 , cli1_2_cloud_A, "client1");
auto client2 = Client::CreateClient(Input2, InpFeat2, 8, 0, cli2_2_cloud_A, "client2");
auto client3 = Client::CreateClient(Input3, InpFeat3, 8, 0, cli3_2_cloud_A, "client3");
vector<EndPoint> chls = {cli1_2_cloud_B, cli2_2_cloud_B, cli3_2_cloud_B};
auto cloud = cloud::CreateCloud(3, chls);
auto client1_func = [client1](){
    try{
    std::cout<<"-----clien1------"<<std::endl;
    client1->GenInitPara();
    std::cout<<"client1 begin dh key exchange..."<<std::endl;
    auto DH_keys = client1->DH_Key_Exchange(client1->GetEndPoint(), 3);
    client1->GenPriSeedsForIDs(DH_keys);
    cout<<"client1 DH key exchange finished"<<endl;
    client1->GenPBF_ForIDs();
    cout<<"client1 generate PBF for IDs finished"<<endl;
    client1->GenGPBF_ForFeat();
    cout<<"client1 generate GPBF for Feat finished"<<endl;
    client1->Outsource_ID_BF();
    cout<<"client1 outsource ID BF finished"<<endl;
    client1->Outsource_Feat_BFs();
    cout<<"client1 outsource Feat BF finished"<<endl;
    client1->DataJoin({1,2});
    cout<<"client1 Data join finished"<<endl;
    }catch(const std::exception &e){
        std::cout<<"client1 exception: "<<e.what()<<std::endl;
    }
};
auto client2_func = [client2](){
    try{
    client2->GenInitPara();
    std::cout<<"client2 begin dh key exchange..."<<std::endl;
    auto DH_keys = client2->DH_Key_Exchange(client2->GetEndPoint(), 3);
    std::cout<<"client2 GenPriSeedsForIDs..."<<std::endl;
    client2->GenPriSeedsForIDs(DH_keys);
    std::cout<<"client2 GenPBF_ForIDs..."<<std::endl;
    client2->GenPBF_ForIDs();
    std::cout<<"client2 GenGPBF_ForFeat..."<<std::endl;
    client2->GenGPBF_ForFeat();
    std::cout<<"client2 Outsource_ID_BF..."<<std::endl;
    client2->Outsource_ID_BF();
    std::cout<<"client2 Outsource_Feat_BFs..."<<std::endl;
    client2->Outsource_Feat_BFs();
    }catch(const std::exception &e){
        std::cout<<"client2 exception: "<<e.what()<<std::endl;
    }
};
auto client3_func = [client3](){
    try{
    client3->GenInitPara();
    std::cout<<"client3 begin dh key exchange..."<<std::endl;
    auto DH_keys = client3->DH_Key_Exchange(client3->GetEndPoint(), 3);
    std::cout<<"client3 GenPriSeedsForIDs..."<<std::endl;
    client3->GenPriSeedsForIDs(DH_keys);
    std::cout<<"client3 GenPBF_ForIDs..."<<std::endl;
    client3->GenPBF_ForIDs();
    std::cout<<"client3 GenGPBF_ForFeat..."<<std::endl;
    client3->GenGPBF_ForFeat();
    std::cout<<"client3 Outsource_ID_BF..."<<std::endl;
    client3->Outsource_ID_BF();
    std::cout<<"client3 Outsource_Feat_BFs..."<<std::endl;
    client3->Outsource_Feat_BFs();
    }catch(const std::exception &e){
        std::cout<<"client3 exception: "<<e.what()<<std::endl;
    }
};
auto cloud_func = [cloud](){
    try{
    cloud->DH_Key_Exchange();
    cloud->ReceiveData();
    //cloud->PrintData();
    cloud->SendEncData();
    cloud->DataJoin();
    }catch(const std::exception &e){
        std::cout<<"cloud exception: "<<e.what()<<std::endl;
    }
};

thread t1(client1_func);
thread t2(client2_func);
thread t3(cloud_func);
thread t4(client3_func);
t3.join();
t1.join();
t2.join();
t4.join();
auto &clientShars = client1->GetFinalShares();
auto &cloudShars = cloud->GetFinalShares();
std::cout<<"-----ClientShare-------"<<std::endl;
for (auto &v : clientShars){
    for(auto & shar :v){
        std::cout<<shar<<std::endl;
    }
}
std::cout<<"-----CloudShare-------"<<std::endl;
for (auto &v : cloudShars){
    for(auto & shar :v){
        std::cout<<shar<<std::endl;
    }
}
RecoverShares(clientShars,cloudShars);

}

