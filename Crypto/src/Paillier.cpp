#include"../include/Paillier.h"
#include"PaiOptimizer.h"
#include<iostream>
namespace CoJoin
{
    bool is_prime(const BInt & p){
        return mpz_probab_prime_p(p.GetOriginal().get_mpz_t(),25)>0;
    }

    void find_gen_to_p(BInt &g, BInt &p, BInt &order, Rand *rand){
        std::cout<<"start generate..."<<std::endl;
        auto alpha = rand->GetRandUnderBits(256);
        alpha.PrintHex();
        mpz_nextprime(alpha.GetOriginal().get_mpz_t(), alpha.GetConstOriginal().get_mpz_t());
        auto q1 = rand->GetRandUnderBits(256);
        mpz_nextprime(q1.GetOriginal().get_mpz_t(), q1.GetOriginal().get_mpz_t());
        std::cout<<"find prime p1..."<<std::endl;
        while(!is_prime(q1 * alpha + BInt(1))){
            q1 = rand->GetRandUnderBits(256);
            mpz_nextprime(q1.GetOriginal().get_mpz_t(), q1.GetOriginal().get_mpz_t());
        }
        std::cout<<"found prime p1"<<std::endl;
        BInt p1 = q1 *alpha + BInt(1);
        auto  h = rand->GetRandUnderN(p1);
        std::cout<<"find g..."<<std::endl;
        while(mpz_cmp_ui(h.powm(q1,p1).GetOriginal().get_mpz_t(),1)==0 || 
        mpz_cmp_ui(h.powm(q1 * alpha * p1, p1*p1).GetOriginal().get_mpz_t(),1)!=0){
            h = rand->GetRandUnderN(p1);
        }
        std::cout<<"found g"<<std::endl;
        g = h.powm(q1,p1);
        p = std::move(p1);
        order = std::move(alpha);
    }
    

    void Paillier::KeyGen(PaiPubKey* pubKey, PaiPriKey* PriKey){
            auto p1 = mRand_->GetRandUnderBits(512).get();
            BInt p;
            mpz_nextprime(p.GetOriginal().get_mpz_t(),((BInt*)p1)->GetOriginal().get_mpz_t());
            
    }
        std::unique_ptr<crypInt> Enc(crypInt * pla, PaiPubKey *pubKey, Rand * rand, PaiOptimizer* opt);
        std::unique_ptr<crypInt> Dec(crypInt * cyp, PaiPriKey *priKey, Rand * rand);
        std::unique_ptr<crypInt> HomAdd(crypInt * cyp, crypInt *num, PaiPubKey *pubKey, Rand *rand, PaiOptimizer* opt);
        void RefreshCyp(crypInt * cyp, Rand *rand);    
} // namespace CoJoin
