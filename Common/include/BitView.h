#pragma once
#include<iostream>
namespace CoJoin
{
    template<typename T>
    class BitView{
        public:
        BitView(T* other): mPtr(other), len(sizeof(T) * 8){}
        ~BitView(){}
        int size(){
            return len;
        }
        bool operator[](const int& idx){
            if(idx >= len){
                std::cout<<"-----------------"<<std::endl;
                std::cout<<"  bitview overflow  "<<std::endl;
                std::cout<<"  return false"<<std::endl;
                return false;
            }
             if constexpr (std::is_same_v<T, __m128i>) {
            // reinterpret为字节数组
            const uint8_t* bytes = reinterpret_cast<const uint8_t*>(mPtr);
            int byteIdx = idx / 8;
            int bitIdx = idx % 8;
            return (bytes[byteIdx] >> bitIdx) & 1;
        } else {
            // 普通类型
            return ((*mPtr) >> idx) & 1;
        }
        }
        private:
        T* mPtr;
        int len;

    };
} // namespace CoJoin
