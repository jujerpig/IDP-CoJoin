#pragma once
#include<openssl/ec.h>
#include"../../Common/include/sslBn.h"
#include<vector>
namespace CoJoin
{   class ECC_field;

    class EC_point{
        public:
        EC_point(ECC_field *ef);

        EC_point(ECC_field *ef,const EC_POINT * other);

        EC_point(EC_point &other);

        EC_point(EC_point&& other);

        ~EC_point();
        
        void SetInfinity();

        ECC_field * GetField();

        EC_POINT * GetOriginal();

        EC_POINT * GetOriginal() const ;

        EC_point operator*(const  sslBN& num);// point * num

        EC_point operator*(const  sslBN& num)const;// point * num

        EC_point operator/(const  sslBN& num); //point *  num^{-1}

        EC_point& operator/=(const  sslBN& num);

        EC_point operator+(const EC_point & other);

        EC_point& operator+=(const EC_point & other);

        EC_point operator=(const EC_point &other);

        void operator=( EC_point &&other);

        void operator *= (const sslBN& num);

        int operator==(const EC_point &other);

        void PrintPoint();

        bool getXY(sslBN& x, sslBN& y);

        bool export_to_bytes(u8 * buf, int len);

        std::vector<u8> export_to_bytes();

        bool export_x_to_bytes(u8 * buf, int len);
        
        bool import_from_bytes(u8* buf, int len); // bytestream stores x||y

        private:
        ECC_field *mField_;
        EC_POINT *mPoint_;
    };

    
} // namespace CoJoin
