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
void find_gen_to_p(BInt *g, BInt *p, BInt *order, Rand *rand){
    cout<<"start generate..."<<endl;
    auto alpha = rand->GetRandUnderBits(256);
    alpha->PrintHex();
    mpz_nextprime(((BInt*)alpha.get())->GetOriginal().get_mpz_t(), ((BInt*)alpha.get())->GetOriginal().get_mpz_t());
    auto q1 = rand->GetRandUnderBits(256);
    mpz_nextprime(((BInt*)q1.get())->GetOriginal().get_mpz_t(), ((BInt*)q1.get())->GetOriginal().get_mpz_t());
    cout<<"find prime p1..."<<endl;
    while(!is_prime(*((BInt*)q1.get()) * *((BInt*)alpha.get()) + BInt(1))){
        q1 = rand->GetRandUnderBits(256);
        mpz_nextprime(((BInt*)q1.get())->GetOriginal().get_mpz_t(), ((BInt*)q1.get())->GetOriginal().get_mpz_t());
    }
    cout<<"found prime p1"<<endl;
    BInt p1 = *((BInt*)q1.get()) * *((BInt*)alpha.get()) + BInt(1);
    auto  h = rand->GetRandUnderN(&p1);
    cout<<"find g..."<<endl;
    while(mpz_cmp_ui(((BInt*)(h->powm(*q1,p1)).get())->GetOriginal().get_mpz_t(),1)==0 || 
    mpz_cmp_ui(((BInt*)(h->powm(*((BInt*)q1.get()) * *((BInt*)alpha.get()) * p1, p1*p1)).get())->GetOriginal().get_mpz_t(),1)!=0){
        h = rand->GetRandUnderN(&p1);
    }
    cout<<"found g"<<endl;
    *g = *(BInt*)(h->powm(*q1,p1)).get();
    *p = p1;
    *order = *((BInt*)alpha.get());
}

class foo{
    public:
    foo(){

    }
    foo(foo&& other){
        cout<<"move constructor"<<endl;
    }
    foo(const foo &other){
        cout<<"copy constructor"<<endl;
    }
 
};
foo fun(){
    foo a;
    return move(a);
}
int main()
{
    foo b ( fun());
 }