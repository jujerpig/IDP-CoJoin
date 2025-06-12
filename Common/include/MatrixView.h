#pragma once
#include"Defines.h"
#include<iostream>
#include<vector>
#include<span>
namespace CoJoin
{
template <class T>
class ArrayView{
    T* mData;
    int mSize;
    public:
    ArrayView(T* begin, int len):mData(begin),mSize(len){}
    T* begin(){
        return mData;
    }
    T* end(){
        return mData+mSize;
    }
    T operator[](const size_t &idx){
        if(idx>=mSize){
            throw std::out_of_range("ArrayView: index out of range");
        }
        return *mData[idx];
    }
};
   
class MatrixView{
    public:   
    static MatrixView* CreateMatrix(u8 * begin, u8* end, int stride){
        if((end-begin) % stride!=0 && (end-begin)!=0 && stride!=0){
            return nullptr;
        }
        return new MatrixView(begin,end,stride);
    }
    
    ArrayView<u8> GetRow(int idx){
        if((idx+1)* mStride > mSize ){
            throw std::out_of_range("BitMatrix: index out of range");
        }
        return ArrayView<u8>(mData + idx * mStride, mStride);
    }
    
    int GetStride(){
        return mStride;
    }
    u8* begin(){
        return mData;
    }
    u8* end(){
        return mData + mSize;
    }
    private:
    MatrixView(u8 * begin, u8* end, int stride):mData(begin), mSize(end - begin), mStride(stride){}
    u8* mData;
    u64 mSize;
    int mStride;

};
} // namespace CoJoin

