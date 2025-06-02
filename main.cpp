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
int main()
{
PRNG png;
BloomFilter bf(10000);
vector<block>data(100);
Time timer;
vector<AES>hashfuncs(7);
png.SetSeed(set_block_from_int(123367));
timer.setTimePoint("start gen input blocks..");
for(int i=0;i<data.size();++i){
    data[i]=png.GetBlock();
}
timer.setTimePoint("start gen seeds..");
for(int i=0;i<hashfuncs.size();++i){
    hashfuncs[i].setKey(png.GetBlock());
    //PrintHexBlock(png.GetBlock());
}
vector<vector<block>>hashs;
for(int i=0;i<data.size();++i){
    vector<block>tmp(hashfuncs.size());
    //PrintHexBlock(data[i]);
    for(int j=0;j<hashfuncs.size();++j){
        tmp[j]=hashfuncs[j].ecbEncBlock(data[i]);
        //PrintHexBlock(tmp[j]);
    }
    hashs.push_back(tmp);
}
bf.insertItems(hashs);

bf.fillEmptyBin();
for(int i=0;i<data.size();++i){
    std::cout<<'('<<i<<"): "<<(int)bf.queryVal(hashs[i])<<std::endl;
}
}