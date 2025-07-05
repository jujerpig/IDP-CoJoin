#include "../include/ECC_point.h"
#include"../include/ECC_field.h"
#include<iostream>

namespace CoJoin
{
        void EC_point::SetInfinity(){
             EC_POINT_set_to_infinity(mField_->GetGroup(), mPoint_);
        }

        EC_point::EC_point(ECC_field *ef): mField_(ef){
            mPoint_=EC_POINT_new(mField_->GetGroup());
        }

        EC_point::EC_point(ECC_field *ef,const EC_POINT * other):mField_(ef){
            mPoint_=EC_POINT_new(mField_->GetGroup());
            EC_POINT_copy(mPoint_,other);
        }

        EC_point::EC_point(EC_point &other):mField_(other.mField_){
            //std::cout<<"copying point from other"<<std::endl;
            mPoint_=EC_POINT_new(mField_->GetGroup());
            EC_POINT_copy(mPoint_,other.mPoint_);
        }

        EC_point::EC_point(EC_point&& other): mField_(other.mField_), mPoint_(other.mPoint_){
            //std::cout<<"move point from other"<<std::endl;
            other.mPoint_=nullptr;
        }

        EC_point::~EC_point(){
            //std::cout<<"delete ec_point.."<<std::endl;
            if(mPoint_ != nullptr){
                EC_POINT_free(mPoint_);
            } 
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

        EC_point EC_point::operator*(const sslBN& bn){
            EC_point res(mField_);
            EC_POINT_mul(mField_->GetGroup(), res.GetOriginal(), NULL, mPoint_, 
            bn.GetOriginal(),get_ctx());
            return res;
        }//point * num

         EC_point EC_point::operator*(const sslBN& bn) const{
            EC_point res(mField_);
            EC_POINT_mul(mField_->GetGroup(), res.GetOriginal(), NULL, mPoint_, 
            bn.GetOriginal(),get_ctx());
            return res;
        } //point * num

        EC_point EC_point::operator/(const  sslBN& num){
            sslBN inv_num;
            EC_point res(mField_);
            BN_mod_inverse(inv_num.GetOriginal(), num.GetOriginal(), mField_->GetOrder().GetOriginal(), get_ctx());
            res = *this * inv_num;
            return res;
        } 

        EC_point& EC_point::operator/=(const  sslBN& num){
            sslBN inv_num;
            BN_mod_inverse(inv_num.GetOriginal(), num.GetOriginal(), mField_->GetOrder().GetOriginal(), get_ctx());
            EC_POINT_mul(mField_->GetGroup(),mPoint_,NULL,mPoint_, inv_num.GetOriginal(), get_ctx());
            return *this;
        } 

        EC_point EC_point::operator+(const EC_point & other){
            EC_point res(mField_);
            EC_POINT_add(mField_->GetGroup(),res.GetOriginal(),
            mPoint_,other.GetOriginal(),get_ctx());
            return res;
        }//p1+p2

        EC_point& EC_point::operator+=(const EC_point & other){
            EC_POINT_add(mField_->GetGroup(),mPoint_,
            mPoint_,other.mPoint_,get_ctx());
            return *this;
        }

        EC_point EC_point::operator=(const EC_point &other){
           EC_POINT_copy(mPoint_,other.mPoint_);
           return *this;    
        }

        void EC_point::operator=( EC_point &&other){
            if(mPoint_ != nullptr){
                //std::cout<<"free old point"<<std::endl;
                EC_POINT_free(mPoint_);
            }
            mPoint_ = other.mPoint_;
            mField_ = other.mField_;
            other.mPoint_ = nullptr;   
        }

        void EC_point::operator *= (const sslBN & num){
            EC_POINT_mul(mField_->GetGroup(),mPoint_, NULL,mPoint_,num.GetOriginal(),get_ctx());
        }

        int EC_point::operator==(const EC_point &other){
            return EC_POINT_cmp(mField_->GetGroup(),mPoint_, other.mPoint_,get_ctx()) == 0;
        }

        bool EC_point::export_to_bytes(u8 * buf, int len){
            int fieldlen = mField_->GetFieldByteLen();
            if(len < fieldlen*2){
                return false;
            }
            
            sslBN x,y;
            getXY(x,y);
            x.export_to_bytes(buf,fieldlen);
            y.export_to_bytes(buf+fieldlen,fieldlen);
            return true;
        }

        std::vector<u8> EC_point::export_to_bytes(){
            int len = mField_->GetExportByteLen();
            int fieldlen = mField_->GetFieldByteLen();
            std::vector<u8> bytes(len);
            sslBN x,y;
            getXY(x,y);
            x.export_to_bytes(bytes.data(),fieldlen);
            y.export_to_bytes(bytes.data()+fieldlen,fieldlen);
            return bytes;
        }

        bool EC_point::export_x_to_bytes(u8 * buf, int len){
            int fieldlen= mField_->GetFieldByteLen();
            if(len < fieldlen){
                return false;
            }
            sslBN x,y;
            getXY(x,y);
            x.export_to_bytes(buf,fieldlen);
            return true;
        }
        bool EC_point::getXY(sslBN& x, sslBN& y){
            if (!EC_POINT_get_affine_coordinates_GFp(mField_->GetGroup(), mPoint_, x.GetOriginal(), y.GetOriginal(), get_ctx())) {
                return false;
            }
            return true;
        }
        bool EC_point::import_from_bytes(u8* buf, int len){
            auto fieldlen = mField_->GetFieldByteLen();
            if(len != fieldlen * 2){
                return false;
            }
            sslBN x, y;
            x.import_from_bytes(buf, fieldlen);
            y.import_from_bytes(buf + fieldlen, fieldlen);
            if (!EC_POINT_set_affine_coordinates_GFp(mField_->GetGroup(),mPoint_, x.GetOriginal(), y.GetOriginal(), get_ctx())){
                return false;
            }
            return true;
        }

        void EC_point::PrintPoint(){
            if (!mPoint_ || !mField_) {
                if(!mPoint_){
                    std::cout<<"Point is null!\n";
                }else
                std::cout << "field is null!\n";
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

 