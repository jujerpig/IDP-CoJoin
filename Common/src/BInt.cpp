#include "../include/BInt.h"
#include<iostream>
#include <memory> 
namespace CoJoin{

void BInt::operator= (const BInt &other){
    mMpz_= other.GetOriginal();
}

void BInt::operator=(BInt && other){
    mMpz_ = std::move(other.mMpz_);
}

bool BInt::operator== (const BInt &other){
    return mMpz_== other.GetOriginal();
}

BInt BInt::operator+ (const BInt &other)const{
    return BInt(mMpz_+other.GetOriginal());
}

BInt  BInt::operator- (const BInt &other) const{
    return BInt(mMpz_-other.GetOriginal());
}

BInt BInt::operator% (const BInt &other) const {
    return BInt(mMpz_ % other.mMpz_);
}

void BInt::operator%= (const BInt &other) {
    mMpz_ %= other.mMpz_;
}

BInt BInt::operator* (const BInt &other) const {
    return BInt(mMpz_*other.GetOriginal());
}

void BInt::operator*= (const BInt &other){
    mpz_mul(mMpz_.get_mpz_t(),mMpz_.get_mpz_t(),other.mMpz_.get_mpz_t());
}
BInt BInt::operator/(const BInt& other){
    BInt res;
    mpz_div(res.mMpz_.get_mpz_t(),mMpz_.get_mpz_t(),other.mMpz_.get_mpz_t());
    return res;
}
BInt BInt::inverse( const BInt& mod){
    BInt res;
    mpz_invert(res.mMpz_.get_mpz_t(),mMpz_.get_mpz_t(), 
                mod.mMpz_.get_mpz_t());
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

BInt BInt::powm( const BInt& num, const BInt& mod) const {
    mpz_class res;
    mpz_powm(res.get_mpz_t(),mMpz_.get_mpz_t(), 
        num.GetConstOriginal().get_mpz_t(),
        mod.GetConstOriginal().get_mpz_t());
    return BInt(std::move(res));
}

std::vector<u8> BInt::export_to_bytes()const{
    size_t required_bytes=(mpz_sizeinbase(mMpz_.get_mpz_t(),2)+7)/8;
    std::vector<u8> byteVec(required_bytes);
    mpz_export(byteVec.data(), &required_bytes, -1, 1, 1, 0, mMpz_.get_mpz_t());
    return byteVec;
}

bool BInt::export_to_bytes(u8* buf, int len){
     size_t required_bytes=GetByteLen();
     //std::cout<<" BInt is required bytelen is: "<<required_bytes<<std::endl;
        if(len<required_bytes){
            std::cout<<"BInt export failed: required size is not enough"<<std::endl;
            return false;
        }
        mpz_export(buf, &required_bytes,-1,1,1,0,mMpz_.get_mpz_t());
        return true;
}

size_t BInt::GetByteLen(){
    return(mpz_sizeinbase(mMpz_.get_mpz_t(),2)+7)/8;
}
}