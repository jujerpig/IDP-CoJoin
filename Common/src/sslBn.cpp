#include"../include/sslBn.h"
#include<iostream>
#include"../include/utils.h"
namespace CoJoin{

    std::unique_ptr<crypInt> sslBN::add(const crypInt& num1){
        if(num1.GetType()!=IntType::BIGNUM){
            throw std::invalid_argument("BInt::add: type mismatch, only BIGNUM supported");
        }
        sslBN res;
        BN_add(res.mBN_,mBN_,dynamic_cast< const sslBN&>(num1).mBN_);
        return std::make_unique<sslBN>(std::move (res));
    }

    void sslBN::iadd(const crypInt& num1){
        if(num1.GetType()!=IntType::BIGNUM){
            throw std::invalid_argument("BInt::add: type mismatch, only BIGNUM supported");
        }
        BN_add(mBN_,mBN_,dynamic_cast< const sslBN&>(num1).mBN_);
    }

    std::unique_ptr<crypInt> sslBN::mul(const crypInt& num1){
        if(num1.GetType()!=IntType::BIGNUM){
            throw std::invalid_argument("BInt::add: type mismatch, only BIGNUM supported");
        }
        sslBN res;
        BN_mul(res.mBN_,mBN_,dynamic_cast< const sslBN&>(num1).mBN_,sslBN::get_ctx());
        return std::make_unique<sslBN>(std::move (res));
    }

    void sslBN::imul(const crypInt& num1){
        if(num1.GetType()!=IntType::BIGNUM){
            throw std::invalid_argument("BInt::add: type mismatch, only BIGNUM supported");
        }
        BN_mul(mBN_,mBN_,dynamic_cast< const sslBN&>(num1).mBN_,sslBN::get_ctx());
    }
    std::unique_ptr<crypInt> sslBN::powm( const crypInt& num, const crypInt& mod){
        if(num.GetType()!=IntType::BIGNUM||mod.GetType()!=IntType::BIGNUM){
            throw std::invalid_argument("BInt::add: type mismatch, only BIGNUM supported");
        }
        sslBN res;
        BN_mod_exp(res.mBN_,mBN_,dynamic_cast<const sslBN&>(num).mBN_,
        dynamic_cast<const sslBN&>(mod).mBN_,sslBN::get_ctx());
        return std::make_unique<sslBN>(std::move (res));
    }

    void sslBN::imod(const crypInt& num1){
        if(num1.GetType()!=IntType::BIGNUM){
            throw std::invalid_argument("BInt::add: type mismatch, only BIGNUM supported");
        }
        BN_mod(mBN_,mBN_,dynamic_cast<const sslBN&>(num1).mBN_,sslBN::get_ctx());
    }

    std::vector<u8>sslBN::export_to_bytes(){
        int required_bytes=BN_num_bytes(mBN_);
        std::vector<u8>byteVec(required_bytes);
        BN_bn2bin(mBN_,byteVec.data());
        reverse_byte_stream(byteVec.data(),byteVec.size());
        return byteVec;
    }

    bool sslBN::import_from_bytes(u8 *buf, int length){
        if(buf==nullptr){
            return false;
        }
        reverse_byte_stream(buf,length);
        BN_bin2bn(buf,length,mBN_);
        return true;
    }
    void sslBN::PrintHex(){
        char* hex_str = BN_bn2hex(mBN_);
        std::cout << hex_str << std::endl;
        OPENSSL_free(hex_str); 
    }  
    void sslBN::PrintInt(){
        char *dec_str=BN_bn2dec(mBN_);
        std::cout << dec_str << std::endl;
        OPENSSL_free(dec_str); 
    }
}