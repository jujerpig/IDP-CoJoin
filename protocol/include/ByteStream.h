#pragma once
#include<iostream>
#include"../../Common/include/Defines.h"
#include"../../Common/include/BInt.h"
#include"../../Crypto/include/ECC_point.h"
#include"../../Crypto/include/ECC_field.h"

namespace CoJoin
{
    class ByteStream{
        public:
        ByteStream() = default;
        ByteStream(u8* other, const size_t& len):mData(other), mSize(len), mPos(0){};
        ~ByteStream() = default;

        u8 ReadU8(){
            if (mPos + 1 > mSize){
                std::cout<<"bytestream read u8 overflow!"<<std::endl;
                return 0;
            }
            auto out = mData[mPos];
            mPos++;
            return out;
        }

        u32 ReadU32(){
            if (mPos + 4 > mSize){
                std::cout<<"bytestream read u32 overflow!"<<std::endl;
                return 0;
            }
            u32 out = 0;
            out = *((u32*)(&mData[mPos]));
            mPos += 4;
            return out;
        }

        u64 ReadU64(){
            if (mPos + 8 > mSize){
                std::cout<<"bytestream read u64 overflow!"<<std::endl;
                return 0;
            }
            u64 out = 0;
            out = *((u64*)(&mData[mPos]));
            mPos += 8;
            return out;
        }

        EC_point ReadPoint(ECC_field * field){
            EC_point out(field);
            if (mPos + field->GetExportByteLen() > mSize){
                std::cout<<"bytestream read point overflow!"<<std::endl;
                return out;
            }
            out.import_from_bytes(mData + mPos, field->GetExportByteLen());
            mPos += field->GetExportByteLen();
            return out;
        }

        BInt ReadPaiCyp(){
            if (mPos + SECURITY_PARAMETER / 8 > mSize){
                std::cout<<"bytestream  read pai cyp overflow!"<<std::endl;
            }
            BInt out;
            out.import_from_bytes(&mData[mPos], PAILLIER_FE_BYTE_LEN);
            mPos += PAILLIER_FE_BYTE_LEN;
            return out;
        }

        void WriteU32(const u32& val){
            if (mPos + 4 > mSize){
                std::cout<<"write overflow"<<std::endl;
                return;
            }
            std::memcpy(&mData[mPos], &val, 4);
            mPos += 4;
        }

        void WritePoint(EC_point& p){
            auto len = p.GetField()->GetExportByteLen();
            if (mPos + len > mSize){
                std::cout<<"write overflow"<<std::endl;
                return;
            }
            p.export_to_bytes(&mData[mPos], len);
            mPos += len;
        }

        void WritePaiCyp(BInt & cyp){
            if (mPos + PAILLIER_FE_BYTE_LEN > mSize){
                std::cout<<"write overflow"<<std::endl;
                return;
            }
            cyp.export_to_bytes(&mData[mPos], PAILLIER_FE_BYTE_LEN);
            mPos += PAILLIER_FE_BYTE_LEN;
        }

        void Open(u8* data, size_t len){
            mData = data;
            mSize = len;
            mPos = 0;
        }

        void ReOpen(u8* data, size_t len){
            Open(data, len);
            mPos = 0;
        }
        private:
        u8 * mData;
        size_t mSize;
        size_t mPos;
    };
} // namespace CoJoin
