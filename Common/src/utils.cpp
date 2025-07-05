#include "../include/utils.h"
#include <iostream>
#include <sstream>
namespace CoJoin{
void PrintHexBlock(const  block &val)
    {
        u8 * bytePtr=(u8*)(&val);
        for(int i=0;i<16;++i)
        {
            std::cout<<std::hex<<static_cast<int>(bytePtr[i])<<' ';
        }
        std::cout<<std::endl;
    }

std::vector<std::string> split (std::string str, char delim)
{
    std::istringstream iss(str);
    std::string item;
    std::vector<std::string> res;
    while (std::getline(iss,item,delim)){
        res.push_back(item);
    }
    return res;
}

void reverse_byte_stream(u8 * buf, int length){
    u8 *l=buf;
    u8 *r=buf+length-1;
    u8 tmp;
    while(l<r){
        tmp=*l;
        *l++=*r;
        *r--=tmp;
    }
}
int rand(){
        std::random_device rd;
 
    // 创建一个基于Mersenne Twister算法的随机数生成器
    std::mt19937 gen(rd());
 
    // 定义一个均匀分布的整数范围，例如从1到100
    std::uniform_int_distribution<> dis(1, 100);
 
    // 使用分布对象和随机数生成器生成一个随机整数
    return dis(gen);
}
}