#pragma once
#include "openssl/bn.h"
#include <iostream>
#include "../../Crypto/include/crypInt.h"
namespace CoJoin{
    struct BN_CTX_Deleter {
        void operator()(BN_CTX* ctx) const {
            if(ctx != nullptr) BN_CTX_free(ctx);
        }
    };
    inline  BN_CTX* get_ctx() {
        thread_local std::unique_ptr<BN_CTX, BN_CTX_Deleter> ctx(BN_CTX_new());
        return ctx.get();
    }

    class sslBN{
        public:
        sslBN(){
            mBN_=BN_new();
        }

        sslBN(const u32& v){
            mBN_=BN_new();
            BN_set_word(mBN_,v);
        }
        
        sslBN(const int& v){
            mBN_=BN_new();
            BN_set_word(mBN_,v);
        }

        sslBN(const block& b){
            mBN_=BN_new();
            u8 * ptr=(u8 *)(&b);
            import_from_bytes(ptr,16);
        }

        sslBN( BIGNUM* other){ 
            if(other != nullptr){
                mBN_ = other;
                other = nullptr;
            }else{
                mBN_ = BN_new(); 
            }
        }

        sslBN(const BIGNUM* other){ 
            mBN_=BN_new(); 
            if (other != nullptr){
                if (!BN_copy(mBN_,other)){
                std::cout<< "sslBN copy failed!" << std::endl;
                std::__throw_bad_alloc();
                }
            }
        }
       
        sslBN(sslBN&& other) {
            mBN_ = other.mBN_;
            other.mBN_=nullptr;
        }

        sslBN(const sslBN & other) {
            mBN_=BN_new();            
            if(!BN_copy(mBN_,other.mBN_)){
                std::cout<< "sslBN copy failed!" << std::endl;
                std::__throw_bad_alloc();
            }
        }

        BIGNUM * GetOriginal()const {
            return mBN_;
        }

        BIGNUM * GetOriginal(){
            return mBN_;
        }

        ~sslBN(){
            if(mBN_!=nullptr){
                BN_free(mBN_);
            }
        }
        void operator=(const sslBN& other);

        void operator=(sslBN&& other);

        sslBN operator+(const sslBN& num);

        sslBN operator*(const sslBN& num);

        sslBN operator%(const sslBN& mod);

        bool operator==(const sslBN& other);

        sslBN powm( const sslBN& exp, const sslBN& mod);

        std::vector<u8>  export_to_bytes();

        bool export_to_bytes(u8* buf, int len);

        bool import_from_bytes(u8 *buf, int length);

        void PrintHex();  

        void PrintInt();

        size_t GetByteLen();

        private:
        BIGNUM *mBN_;
    };
}