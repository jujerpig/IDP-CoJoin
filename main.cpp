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
ExpElgamal elgamal;
std::unique_ptr<crypInt> pla = std::make_unique<sslBN>(0);
auto cypher = elgamal.Elg_exp_enc(pla.get());
if(elgamal.DecIsZero(cypher)){
    cout<<"the encrypted is 0"<<std::endl;
}
cypher.first.PrintPoint();
elgamal.ReRandCyp(cypher);
if(elgamal.DecIsZero(cypher)){
    cout<<"the encrypted is 0"<<std::endl;
}
cypher.first.PrintPoint();
}