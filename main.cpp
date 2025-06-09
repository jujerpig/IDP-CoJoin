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
void find_gen_to_p(BInt &g, BInt &p, BInt &order, Rand *rand){
    cout<<"start generate..."<<endl;
    auto alpha = rand->GetRandUnderBits(256);
    alpha.PrintHex();
    mpz_nextprime(alpha.GetOriginal().get_mpz_t(), alpha.GetConstOriginal().get_mpz_t());
    auto q1 = rand->GetRandUnderBits(256);
    mpz_nextprime(q1.GetOriginal().get_mpz_t(), q1.GetOriginal().get_mpz_t());
    cout<<"find prime p1..."<<endl;
    while(!is_prime(q1 * alpha + BInt(1))){
        q1 = rand->GetRandUnderBits(256);
        mpz_nextprime(q1.GetOriginal().get_mpz_t(), q1.GetOriginal().get_mpz_t());
    }
    cout<<"found prime p1"<<endl;
    BInt p1 = q1 *alpha + BInt(1);
    auto  h = rand->GetRandUnderN(p1);
    cout<<"find g..."<<endl;
    while(mpz_cmp_ui(h.powm(q1,p1).GetOriginal().get_mpz_t(),1)==0 || 
    mpz_cmp_ui(h.powm(q1 * alpha * p1, p1*p1).GetOriginal().get_mpz_t(),1)!=0){
        h = rand->GetRandUnderN(p1);
    }
    cout<<"found g"<<endl;
    g = h.powm(q1,p1);
    p = std::move(p1);
    order = std::move(alpha);
}


int main()
{
Rand rnd(24125);
BInt g,p,alpha;
find_gen_to_p(g,p,alpha,&rnd);
auto res = g.powm(alpha,p);
cout<<"g is :"<<endl;
g.PrintHex();
auto v = p.export_to_bytes();
cout<<"the size of p is: "<<v.size()<<endl;
res.PrintHex();
auto n2 = g.powm(alpha* p ,p*p);
n2.PrintHex();
 }