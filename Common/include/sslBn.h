#pragma once
#include "openssl/bn.h"
#include "../../Crypto/include/crypInt.h"
namespace CoJoin{
    struct BN_CTX_Deleter {
        void operator()(BN_CTX* ctx) const {
            if(ctx != nullptr) BN_CTX_free(ctx);
        }
    };
    class sslBN: public crypInt{
        public:
        sslBN(): crypInt(IntType::BIGNUM){
            mBN_=BN_new();
        }

        sslBN(const int& v): crypInt(IntType::BIGNUM){
            mBN_=BN_new();
            BN_set_word(mBN_,v);
        }

        sslBN(const block& b): crypInt(IntType::BIGNUM){
            mBN_=BN_new();
            u8 * ptr=(u8 *)(&b);
            import_from_bytes(ptr,16);
        }
        sslBN( BIGNUM* other): crypInt(IntType::BIGNUM){
            if(other!=nullptr){
               mBN_= other;
            }
        }
        sslBN(const u64 &other): crypInt(IntType::BIGNUM){
            mBN_=BN_new();
            BN_set_word(mBN_,other);
        }
       
        sslBN(sslBN&& other): crypInt(IntType::BIGNUM),mBN_(other.mBN_) {
            other.mBN_=nullptr;
        }

        sslBN(const sslBN & other): crypInt(IntType::BIGNUM) {
            mBN_=BN_new();            
            if(!BN_copy(mBN_,other.mBN_)){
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
        static BN_CTX* get_ctx() {
            thread_local std::unique_ptr<BN_CTX, BN_CTX_Deleter> ctx(BN_CTX_new());
            return ctx.get();
        }

        std::unique_ptr<crypInt> add(const crypInt& num1) override;
        void iadd(const crypInt& num1) override;
        std::unique_ptr<crypInt> mul(const crypInt& num) override;
        void imul(const crypInt& num1) override;
        std::unique_ptr<crypInt> powm( const crypInt& num, const crypInt& mod) override;
        void imod(const crypInt& num1) override;
        std::vector<u8>  export_to_bytes() override;
        bool import_from_bytes(u8 *buf, int length) override;
        void PrintHex() override;  
        void PrintInt() override;
        private:
        BIGNUM *mBN_;
    };
}