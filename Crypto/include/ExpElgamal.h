#pragma once
#include"ECC_field.h"
#include"../../Common/include/sslBn.h"
#include<memory>
#include<iostream>

namespace CoJoin{
    class ExpElgamal{
        public:
        ExpElgamal(ECC_field * field):mECField_(field),mPubKey_(mECField_){
            mPriKey_=mECField_->Get_rnd_num();
            auto g = mECField_->GetGenerator();
            mPubKey_ = g * mPriKey_;
        }
        ~ExpElgamal(){
          //delete mECField_;
        }
        
        const EC_point&  GetPubKey(){
            return mPubKey_;
        }

        std::pair<EC_point,EC_point> Elg_exp_enc(sslBN plaintext);


        bool DecIsZero(const std::pair<EC_point,EC_point> & cyphertext);

        void ReRandCyp(std::pair<EC_point,EC_point> & cyphertext);

        
        private:
        ECC_field *mECField_;
        sslBN mPriKey_;
        EC_point mPubKey_;
    };
}