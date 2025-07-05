#include"../include/Paillier.h"
#include"../include/PaiOptimizer.h"
#include"../../protocol/include/utils.h"
#include<iostream>
namespace CoJoin
{
    bool is_prime(const BInt & p){
        return mpz_probab_prime_p(p.GetOriginal().get_mpz_t(),25)>0;
    }

    void find_gen_to_p(BInt &g, BInt &p, BInt &order, Rand *rand){
        std::cout<<"start generate..."<<std::endl;
        auto alpha = rand->GetRandUnderBits(SECURITY_PARAMETER/4);
        mpz_nextprime(alpha.GetOriginal().get_mpz_t(), alpha.GetConstOriginal().get_mpz_t());
        auto q1 = rand->GetRandUnderBits(SECURITY_PARAMETER/4);
        mpz_nextprime(q1.GetOriginal().get_mpz_t(), q1.GetOriginal().get_mpz_t());
        std::cout<<"find prime p1..."<<std::endl;
        while(!is_prime(q1 * alpha + BInt(1))){
            q1 = rand->GetRandUnderBits(SECURITY_PARAMETER/4);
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
    
    BInt mu(const BInt& x, const BInt& n){
        return (x-BInt(1))/n;
    }//(x-1)/n

    void Paillier::KeyGen(PaiPubKey& pubKey, PaiPriKey& PriKey){
        BInt g1, g2, p1, p2, alpha1, alpha2;
        find_gen_to_p(g1,p1,alpha1,mRand_);
        find_gen_to_p(g2,p2,alpha2,mRand_);
        while(p2==p1){
            std::cout<<"p2 == p1, refind p2..."<<std::endl;
            find_gen_to_p(g2,p2,alpha2,mRand_);
        }
        BInt n = p1 * p2;
        BInt g = (g1*p2*p2.inverse(p1)+ g2*p1*p1.inverse(p2))% n;
        BInt alpha = alpha1 * alpha2;
        pubKey.g = g;
        pubKey.n2 = n*n;
        pubKey.n = n;
        PriKey.g = g;
        PriKey.p = p1;
        PriKey.q = p2;
        PriKey.alpha = alpha; 
        PriKey.n = n;
        PriKey.n2 = n*n;    
    }
    BInt Paillier::Enc(const BInt& pla, PaiOptimizer* opt){
        return opt->EncMsg(pla);
    }
    
    BInt Paillier::Dec(const BInt& cyp, PaiPriKey &priKey){
        BInt& g = priKey.g;
        BInt& alpha = priKey.alpha;
        BInt& n2 = priKey.n2;
        BInt& n = priKey.n;
        auto part1 = mu(cyp.powm(priKey.alpha,n2),n);
        auto part2 = mu((g.powm(alpha,n2)),n).inverse(n);
        return (part1 * part2) % n;
    }

    BInt Paillier::HomAdd(const BInt& cyp, const BInt& m, PaiOptimizer* opt){
        BInt gm = opt->Compute_gm(m);
        return cyp * gm;
    }

    void Paillier::RefreshCyp(BInt& cyp, PaiOptimizer* opt){
        cyp *= opt->GenNoise();
        cyp %= opt->GetPubKey()->n2;
    }
    
    bool Paillier::DecIsZero(const BInt& cyp, PaiPriKey &priKey){
        auto recv = Dec(cyp,priKey);
        std::cout<<"DecIsZero: ";
        recv.PrintHex();
        auto res = (recv % BInt(Z_2_32));
        return (res == BInt(0));
    }
} // namespace CoJoin
