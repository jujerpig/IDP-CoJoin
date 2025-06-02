#include "../include/BInt.h"
#include<iostream>
#include <memory> 
namespace CoJoin{
BInt& BInt::operator= (const BInt &other){
    mMpz_= other.GetOriginal();
    return *this;
}

bool BInt::operator== (const BInt &other){
    return mMpz_==other.GetOriginal();
}

BInt BInt::operator+ (const BInt &other)
{
    return BInt(mMpz_+other.GetOriginal());
}

BInt  BInt::operator- (const BInt &other){
    return BInt(mMpz_-other.GetOriginal());
}

BInt BInt::operator% (const BInt &other){
    return BInt(mMpz_ % other.GetOriginal());
}
BInt BInt::operator* (const BInt &other){
    return BInt(mMpz_*other.GetOriginal());
}
BInt BInt::Bpowm( const BInt& exp, const BInt& mod){
    mpz_class res;
    mpz_powm(res.get_mpz_t(), 
             mMpz_.get_mpz_t(),
             exp.mMpz_.get_mpz_t(),
             mod.mMpz_.get_mpz_t() 
            );
    return BInt(std::move(res));
}

BInt BInt::inverse(const BInt& source, const BInt& mod){
    BInt res;
    mpz_invert(res.GetOriginal().get_mpz_t(),source.GetOriginal().get_mpz_t(), 
                mod.GetOriginal().get_mpz_t());
    return res;
}

void BInt::PrintHex(){
    std::cout<<std::hex<<mMpz_<<std::endl;
}

void BInt::PrintInt(){
    gmp_printf("%Zd",mMpz_.get_mpz_t());
    std::cout<<std::endl;
    //std::cout<<mMpz_<<std::endl;
}

bool BInt::import_from_bytes(u8 *buf, int length){
    if(!buf || length<=0){
        return false;
    }
    mpz_import(mMpz_.get_mpz_t(),length,-1,1,0,0,buf);
    return true;
}
std::unique_ptr<crypInt> BInt::add(const crypInt& num1){
    if (num1.GetType() != IntType::MPZ_CLASS){
        throw std::invalid_argument("BInt::add: type mismatch, only MPZ_CLASS supported");
    }
    const BInt& n1 = dynamic_cast<const BInt&>(num1); 
    return std::make_unique<BInt>(*this+n1);
}

void BInt::iadd(const crypInt& num){
    if (num.GetType() != IntType::MPZ_CLASS){
        throw std::invalid_argument("BInt::add: type mismatch, only MPZ_CLASS supported");
    }
    const BInt& n = dynamic_cast<const BInt&>(num); 
    mMpz_*=n.GetOriginal();
}

void BInt::imul(const crypInt& num1){
    if (num1.GetType() != IntType::MPZ_CLASS){
        throw std::invalid_argument("BInt::add: type mismatch, only MPZ_CLASS supported");
    }
    const BInt& n = dynamic_cast<const BInt&>(num1); 
    mMpz_*=n.GetOriginal();
}

void BInt::imod(const crypInt& num1){
    if (num1.GetType() != IntType::MPZ_CLASS){
        throw std::invalid_argument("BInt::add: type mismatch, only MPZ_CLASS supported");
    }
    const BInt& n = dynamic_cast<const BInt&>(num1); 
    mMpz_%=n.GetOriginal();
}

std::unique_ptr<crypInt>  BInt::mul(const crypInt& num){
    if (num.GetType() != IntType::MPZ_CLASS){
        throw std::invalid_argument("BInt::add: type mismatch, only MPZ_CLASS supported");
    }
    const BInt& n1 = dynamic_cast<const BInt&>(num); 
    return std::make_unique<BInt>(*this*n1);
}

std::unique_ptr<crypInt>  BInt::powm( const crypInt& num, const crypInt& mod){
    if (num.GetType() != IntType::MPZ_CLASS||mod.GetType() != IntType::MPZ_CLASS){
        throw std::invalid_argument("BInt::add: type mismatch, only MPZ_CLASS supported");
    }
    const BInt& n1 = dynamic_cast<const BInt&>(num); 
    const BInt& m = dynamic_cast<const BInt&>(mod); 
    return std::make_unique<BInt>(Bpowm(n1,m));
}

std::vector<u8> BInt::export_to_bytes(){
    size_t required_bytes=(mpz_sizeinbase(mMpz_.get_mpz_t(),2)+7)/8;
    std::vector<u8> byteVec(required_bytes);
    mpz_export(byteVec.data(),&required_bytes,-1,1,1,0,mMpz_.get_mpz_t());
    return byteVec;
}
}