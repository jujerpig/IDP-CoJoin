#include"../include/Paillier.h"
#include"PaiOptimizer.h"

namespace CoJoin
{
    bool is_prime(const BInt & p){
        return mpz_probab_prime_p(p.GetOriginal().get_mpz_t(),25)>0;
    }
    void find_gen_to_p(BInt *g, BInt *p, BInt *order, Rand *rand){
        BInt* alpha = (BInt *)rand->GetRandUnderBits(80).get();
        mpz_nextprime(alpha->GetOriginal().get_mpz_t(), alpha->GetOriginal().get_mpz_t());
        BInt* q1 = (BInt *)rand->GetRandUnderBits(420).get();
        mpz_nextprime(q1->GetOriginal().get_mpz_t(), q1->GetOriginal().get_mpz_t());
        while(!is_prime(*q1 * *alpha + BInt(1))){
            q1 = (BInt *)rand->GetRandUnderBits(420).get();
            mpz_nextprime(q1->GetOriginal().get_mpz_t(), q1->GetOriginal().get_mpz_t());
        }
        BInt p1 = *q1 * *alpha + BInt(1);
        BInt* h = (BInt *)rand->GetRandUnderN(&p1).get();
      
        while(mpz_cmp_ui(((BInt*)(h->powm(*q1,p1)).get())->GetOriginal().get_mpz_t(),1)!=0){
            h = (BInt *)rand->GetRandUnderN(&p1).get();
        }
        *g = *(BInt*)(h->powm(*q1,p1)).get();
        *p = p1;
        *order = *alpha;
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
