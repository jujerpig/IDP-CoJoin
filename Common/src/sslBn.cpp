#include"../include/sslBn.h"
#include<iostream>
#include"../include/utils.h"
namespace CoJoin{

    void sslBN::operator=(const sslBN& other){
        BN_copy(mBN_,other.mBN_);
    }

    void sslBN::operator=(sslBN&& other){
        mBN_ = other.mBN_;
        other.mBN_ = nullptr;
    }

    sslBN sslBN::operator+(const sslBN& num){
        sslBN res;
        BN_add(res.mBN_,mBN_, num.mBN_);
        return res;
    }

    sslBN sslBN::operator*(const sslBN& num){
        sslBN res;
        BN_mul(res.mBN_,mBN_,num.mBN_,get_ctx());
        return res;
    }

    sslBN sslBN::operator%(const sslBN& mod){
        sslBN res;
        BN_mod(res.mBN_,mBN_,mod.mBN_,get_ctx());
        return res;
    }
    bool sslBN::operator==(const sslBN& other){
        return BN_cmp(mBN_,other.mBN_)==0;
    }

   sslBN sslBN::powm( const sslBN& num, const sslBN& mod){
        sslBN res;
        BN_mod_exp(res.mBN_,mBN_,num.mBN_,mod.mBN_,get_ctx());
        return res;
    }

    std::vector<u8>sslBN::export_to_bytes(){
        int required_bytes=BN_num_bytes(mBN_);
        std::vector<u8>byteVec(required_bytes);
        BN_bn2bin(mBN_,byteVec.data());
        reverse_byte_stream(byteVec.data(),byteVec.size());
        return byteVec;
    }

    bool sslBN::export_to_bytes(u8* buf, int len){
        int required_bytes=BN_num_bytes(mBN_);
        if(len<required_bytes){
            return false;
        }
        BN_bn2bin(mBN_,buf);
        reverse_byte_stream(buf,required_bytes);
        return true;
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
    size_t sslBN::GetByteLen(){
        return BN_num_bytes(mBN_);
    }
}