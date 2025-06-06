#include "../include/ECC_point.h"
#include"../include/ECC_field.h"
#include<iostream>

namespace CoJoin
{
        EC_point::EC_point(ECC_field *ef): mField_(ef){
            mPoint_=EC_POINT_new(mField_->GetGroup());
        }

        EC_point::EC_point(ECC_field *ef,const EC_POINT * other):mField_(ef){
            mPoint_=EC_POINT_new(mField_->GetGroup());
            EC_POINT_copy(mPoint_,other);
        }

        EC_point::EC_point(EC_point &other):mField_(other.mField_){
            mPoint_=EC_POINT_new(mField_->GetGroup());
            EC_POINT_copy(mPoint_,other.mPoint_);
        }

        EC_point::EC_point(EC_point&& other): mField_(other.mField_), mPoint_(other.mPoint_){
            mPoint_=nullptr;
        }

        EC_point::~EC_point(){
            EC_POINT_free(mPoint_);
        }

        ECC_field * EC_point::GetField(){
            return mField_;
        }

        EC_POINT * EC_point::GetOriginal(){
            return mPoint_;
        }

        EC_POINT * EC_point::GetOriginal() const {
            return mPoint_;
        }

        EC_point EC_point::operator*(crypInt* bn){
            if(bn->GetType()!= IntType::BIGNUM){
                std::cout<<"wrong cryptInt type"<<std::endl;
            }
            EC_point res(mField_);
            EC_POINT_mul(mField_->GetGroup(),res.GetOriginal(),NULL,mPoint_, 
            static_cast<sslBN*>(bn)->GetOriginal(),get_ctx());
            return res;
        }//point * num

        EC_point EC_point::operator+(const EC_point & other){
            EC_point res(mField_);
            EC_POINT_add(mField_->GetGroup(),res.GetOriginal(),
            mPoint_,other.GetOriginal(),get_ctx());
            return res;
        }//p1+p2

        EC_point EC_point::operator=(const EC_point &other){
           EC_POINT_copy(mPoint_,other.mPoint_);
           return *this;    
        }
        void EC_point::operator *= (crypInt * num){
            sslBN * n = static_cast<sslBN * >(num);
            EC_POINT_mul(mField_->GetGroup(),mPoint_, NULL,mPoint_,n->GetOriginal(),get_ctx());
        }
        int EC_point::operator==(const EC_point &other){
            return EC_POINT_cmp(mField_->GetGroup(),mPoint_, other.mPoint_,get_ctx());
        }

        void EC_point::PrintPoint(){
            if (!mPoint_ || !mField_) {
                std::cout << "Point or field is null!\n";
                return;
            }
            // 创建一个 BIGNUM 字符串缓冲区
            char* buf = nullptr;
            // 转换为十六进制字符串
            buf = EC_POINT_point2hex(mField_->GetGroup(), mPoint_, POINT_CONVERSION_UNCOMPRESSED, nullptr);
            if (buf) {
                std::cout << "EC Point: " << buf << std::endl;
                OPENSSL_free(buf);
            } else {
                std::cout << "Failed to convert EC_POINT to hex string." << std::endl;
            }
        }

    
} // namespace CoJoin

 