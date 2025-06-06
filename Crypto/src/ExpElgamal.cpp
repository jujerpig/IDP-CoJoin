#include"../include/ExpElgamal.h"

namespace CoJoin{
    std::pair<EC_point,EC_point> ExpElgamal::Elg_exp_enc(crypInt * plaintext){
        if( plaintext->GetType() != IntType::BIGNUM){
            return {EC_point(mECField_),EC_point(mECField_)};
        }
        auto r = mECField_->Get_rnd_num();
        auto g_exp_pla = mECField_->GetGenerator() * plaintext;
        EC_point cyp1(mECField_->GetGenerator() * r.get());
        EC_point cyp2(g_exp_pla + (*mPubKey_* r.get()));
        return {cyp1,cyp2};
    }

    bool ExpElgamal::DecIsZero(std::pair<EC_point,EC_point> & cyphertext){
         
        return (cyphertext.first * mPriKey_.get() == cyphertext.second)== 0;
    }
    
    void ExpElgamal::ReRandCyp(std::pair<EC_point,EC_point> & cyphertext){
        auto r = mECField_->Get_rnd_num();
        cyphertext.first  *= r.get();
        cyphertext.second *= r.get();
    }

}