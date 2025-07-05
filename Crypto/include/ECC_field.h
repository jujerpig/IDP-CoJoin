#pragma once
#include"../../Common/include/Defines.h"
#include"../../Common/include/sslBn.h"
#include"crypInt.h"
#include<openssl/ec.h>
#include <openssl/obj_mac.h>
#include"ECC_point.h"
#include <iostream>

namespace CoJoin{

    class ECC_field{
        public:
        ECC_field(){
            mEC_field = EC_GROUP_new_by_curve_name(NID_secp256k1);
        };
        ~ECC_field(){
            EC_GROUP_free(mEC_field);
        }
        
        sslBN Get_rnd_num(){
            sslBN res;
            BN_rand_range(res.GetOriginal(), EC_GROUP_get0_order(mEC_field));
            return res;
        }
        
        EC_point Get_rnd_point(){
            auto num = Get_rnd_num();
            auto g = GetGenerator();
            return g * num;
        }
        
        EC_point GetGenerator(){
            return EC_point(this, EC_GROUP_get0_generator(mEC_field));
        }
        
        EC_GROUP* GetGroup() const {
            return mEC_field;
        }

        int GetFieldByteLen(){
            return (EC_GROUP_get_degree(mEC_field)+7)/8;
        }

        int GetExportByteLen(){
            return 2 * GetFieldByteLen();
        }

        sslBN GetOrder(){
            return sslBN(EC_GROUP_get0_order(mEC_field));
        }

        private:
        EC_GROUP* mEC_field;
    };

    
 
}