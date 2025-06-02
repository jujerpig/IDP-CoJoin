#pragma once
#include "../../thirld_party/gmp-6.3.0/gmpxx.h"
#include "Defines.h"
#include "../../Crypto/include/crypInt.h"
#include <vector>
#include<iostream>
namespace CoJoin{

class BInt: public crypInt{
    public:
    BInt(const mpz_class & mpz_val):crypInt(IntType::MPZ_CLASS){
        mMpz_=mpz_val;
    };

    BInt(mpz_class&& mpz_val):crypInt(IntType::MPZ_CLASS),mMpz_(mpz_val){}

    BInt(int &v):crypInt(IntType::MPZ_CLASS){
        mMpz_=v;
    }

    BInt(block &b):crypInt(IntType::MPZ_CLASS){
        mMpz_= 0;
        import_from_bytes((u8 *)(&b),16);
    }
    BInt():crypInt(IntType::MPZ_CLASS){};
    ~BInt(){};
    
    BInt& operator= (const BInt &other);
    bool operator== (const BInt &other);
    BInt operator+ (const BInt &other);
    BInt operator- (const BInt &other);
    BInt operator% (const BInt &other);
    BInt operator+ (const int &v){
        return BInt(mMpz_+mpz_class(v));
    };
    BInt operator* (const BInt &other);
    std::unique_ptr<crypInt> add(const crypInt& num1) override;
    void iadd(const crypInt& num1) override;
    std::unique_ptr<crypInt> mul(const crypInt& num) override;
    void imul(const crypInt& num1) override;
    std::unique_ptr<crypInt> powm( const crypInt& num, const crypInt& mod) override;
    void imod(const crypInt& num1) override;
    std::vector<u8>  export_to_bytes() override;
    bool import_from_bytes(u8 *buf, int length) override;
    
    BInt Bpowm( const BInt& exp, const BInt& mod);
     mpz_class GetOriginal() const{
        return mMpz_;
    };
   
    BInt inverse(const BInt& source, const BInt& mod);
    void PrintHex() override;  
    void PrintInt() override;

    private:
    mpz_class mMpz_;
    
};
}