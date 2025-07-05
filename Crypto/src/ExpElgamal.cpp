#include"../include/ExpElgamal.h"

namespace CoJoin{
    std::pair<EC_point,EC_point> ExpElgamal::Elg_exp_enc(sslBN plaintext){
        auto r = mECField_->Get_rnd_num();
        auto g_exp_pla = mECField_->GetGenerator() * plaintext;
        EC_point cyp1 = mECField_->GetGenerator() * r;
        EC_point cyp2 = g_exp_pla + (mPubKey_* r);
        return {cyp1,cyp2};
    }

    bool ExpElgamal::DecIsZero(const std::pair<EC_point,EC_point> & cyphertext){
         
        return (cyphertext.first * mPriKey_) == cyphertext.second;
    }

 
    void ExpElgamal::ReRandCyp(std::pair<EC_point,EC_point> & cyphertext){
        auto r = mECField_->Get_rnd_num();
        cyphertext.first  *= r;
        cyphertext.second *= r;
    }

}