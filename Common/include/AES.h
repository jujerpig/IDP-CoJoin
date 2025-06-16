#pragma once
#include"Defines.h"

namespace CoJoin{

class AES
{
    public:
    AES(){};
    AES(const block& key){
        setKey(key);
    }
    ~AES(){};
    block ecbEncBlock(const block & plaintext);
    void setKey(const block & userKey);
    block ecbDecBlock(const block & cyphertext);
    private:
    block mRoundKey[11];
};

}