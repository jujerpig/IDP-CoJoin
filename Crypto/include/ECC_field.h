#pragma once
#include"../../Common/include/Defines.h"
#include"../../Common/include/sslBn.h"
#include"crypInt.h"
#include<openssl/ec.h>
#include <openssl/obj_mac.h>
namespace CoJoin{
    class EC_point{
        public:
        EC_point(ECC_field *ef):mField_(ef){
            mPoint_=EC_POINT_new(mField_->GetGroup());
        }
        ~EC_point(){
            EC_POINT_free(mPoint_);
        }
        EC_POINT * GetOriginal(){
            return mPoint_;
        }
        EC_POINT * GetOriginal() const {
            return mPoint_;
        }
        std::unique_ptr<EC_point> operator*(std::unique_ptr<crypInt> bn){
            auto res=std::make_unique<EC_point>(mField_);
            EC_POINT_mul(mField_->GetGroup(),res->GetOriginal(),NULL,mPoint_, 
            static_cast<sslBN*>(bn.get())->GetOriginal(),get_ctx());
            return res;
        }//point * num
        std::unique_ptr<EC_point>& operator+(std::unique_ptr<EC_point>other){
            auto res=std::make_unique<EC_point>(mField_);

        }//p1+p2
        private:
        ECC_field *mField_;
        EC_POINT *mPoint_;
    };

    class ECC_field{
        public:
        ECC_field(){
            mEC_field = EC_GROUP_new_by_curve_name(NID_secp256k1);
        };
        ~ECC_field(){
            
        }
        std::unique_ptr<crypInt> Get_rnd_num(){
            auto ptr = std::make_unique<sslBN>();
            BN_rand_range(ptr->GetOriginal(), EC_GROUP_get0_order(mEC_field));
            return ptr;
        }
        
        std::unique_ptr<EC_point> Get_rnd_point(){
            auto num = Get_rnd_num();
            sslBN *bn=static_cast<sslBN*>(num.get());
            auto ptr = std::make_unique<EC_point>(this);
            EC_POINT_mul(mEC_field,ptr->GetOriginal(),bn->GetOriginal(),NULL,NULL,get_ctx());
        }
        
        const EC_POINT * GetGenerator(){
            return EC_GROUP_get0_generator(mEC_field);
        }

        EC_GROUP* GetGroup() const {
            return mEC_field;
        }

        private:
        EC_GROUP* mEC_field;
    };
}