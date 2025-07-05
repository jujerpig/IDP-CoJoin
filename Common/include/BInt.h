#pragma once
#include "../../thirld_party/gmp-6.3.0/gmpxx.h"
#include "Defines.h"
#include "../../Crypto/include/crypInt.h"
#include <vector>
#include<iostream>
namespace CoJoin{

class BInt{
    public:
    BInt(const mpz_class & mpz_val){
        mMpz_=mpz_val;
    };

    BInt(const BInt & other):mMpz_(other.mMpz_){};

    BInt(BInt && other): mMpz_(std::move(other.mMpz_)){}
    
    BInt(mpz_class&& mpz_val):mMpz_(std::move(mpz_val)){}

    BInt(const int &v){
        mMpz_= v;
    }
    
    BInt(const long& v){
        mMpz_ = v;
    }

    BInt(const u32 &v){
        mMpz_ = v;
    }

    BInt(block &b){
        mMpz_= 0;
        import_from_bytes((u8 *)(&b),16);
    }

    BInt(){};

    ~BInt(){}; 

    BInt operator- (const BInt &other)const;

    BInt operator% (const BInt &other)const;

    void operator%= (const BInt &other);

    BInt operator+ (const int &v)const{
        return BInt(mMpz_+mpz_class(v));
    };

    BInt operator+(const BInt &other)const;

    BInt operator* (const BInt &other)const;

    void operator*= (const BInt &other);

    bool operator==(const BInt &other);

    void operator=(const BInt &other);

    void operator=(BInt && other);

    BInt operator/(const BInt& other);

    BInt powm(const BInt& num, const BInt& mod) const;

    std::vector<u8>  export_to_bytes() const;

    bool export_to_bytes(u8* buf, int len);

    bool import_from_bytes(u8 *buf, int length) ;

    BInt inverse( const BInt& mod);

    mpz_class GetOriginal() const{
        return mMpz_;
    };

    mpz_class GetOriginal(){
        return mMpz_;
    };

    const mpz_class& GetConstOriginal()const {
        return mMpz_;
    }

    size_t GetByteLen();

    void PrintHex();  

    void PrintInt();

    private:
    mpz_class mMpz_;  
};

}