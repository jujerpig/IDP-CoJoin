#pragma once
#include<memory>
#include<vector>
#include "../../Common/include/Defines.h"


namespace CoJoin{
    enum class IntType{
    MPZ_CLASS,
    BIGNUM
    };
    class  crypInt{
        public:
        crypInt(IntType type):mType_(type){};
        virtual ~crypInt()=default;
        virtual std::unique_ptr<crypInt> add(const crypInt& num)=0;
        virtual void iadd(const crypInt& num)=0; //in place add 
        virtual std::unique_ptr<crypInt> mul(const crypInt& num) =0;
        virtual void imul(const crypInt& num)=0; //in place mul 
        virtual std::unique_ptr<crypInt> powm( const crypInt& num, const crypInt& mod)=0;
        virtual void imod(const crypInt& num)=0; //in place mod 
        virtual bool import_from_bytes(u8 *buf, int length)=0;
        virtual std::vector<u8>  export_to_bytes()=0;
        virtual void PrintInt()=0;
        virtual void PrintHex()=0;
        IntType GetType() const {
            return mType_;
        } ;
        private:
        IntType mType_;
    };
}