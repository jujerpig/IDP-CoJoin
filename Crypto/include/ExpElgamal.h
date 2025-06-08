#pragma once
#include"ECC_field.h"
#include"../../Common/include/sslBn.h"
#include<memory>


namespace CoJoin{
    class ExpElgamal{
        public:
        ExpElgamal(){
            mECField_=new ECC_field();
            mPriKey_=mECField_->Get_rnd_num();
            mPubKey_=std::make_unique<EC_point>(mECField_);
           ( *mPubKey_) = (mECField_->GetGenerator()* mPriKey_.get());
        }


        ~ExpElgamal(){
          delete mECField_;
        }
        
        const EC_point * GetPubKey(){
            return mPubKey_.get();
        }

        std::pair<EC_point,EC_point> Elg_exp_enc(crypInt * plaintext);


        bool DecIsZero(std::pair<EC_point,EC_point> & cyphertext);

        void ReRandCyp(std::pair<EC_point,EC_point> & cyphertext);

        std::unique_ptr<EC_point> mPubKey_;
        private:
        ECC_field *mECField_;
        std::unique_ptr<crypInt> mPriKey_;
    };
}