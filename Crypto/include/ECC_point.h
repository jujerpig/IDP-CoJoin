#pragma once
#include<openssl/ec.h>
#include"../../Common/include/sslBn.h"
namespace CoJoin
{   class ECC_field;

    class EC_point{
        public:
        EC_point(ECC_field *ef);

        EC_point(ECC_field *ef,const EC_POINT * other);

        EC_point(EC_point &other);

        EC_point(EC_point&& other);

        ~EC_point();

        ECC_field * GetField();

        EC_POINT * GetOriginal();

        EC_POINT * GetOriginal() const ;

        EC_point operator*(const  sslBN& num);// point * num

        EC_point operator+(const EC_point & other);

        EC_point operator=(const EC_point &other);

        void operator *= (const sslBN& num);

        int operator==(const EC_point &other);

        void PrintPoint();

        private:
        ECC_field *mField_;
        EC_POINT *mPoint_;
    };

    
} // namespace CoJoin
