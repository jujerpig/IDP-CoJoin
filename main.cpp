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
PaiPriKey sk;
PaiPubKey pk;
Paillier pai;
pai.KeyGen(pk,sk);
cout<<pk.n.GetByteLen()<<endl;
 }