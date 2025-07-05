#include"../include/BF.h"
#include<iostream>
#include"../../Common/include/utils.h"
namespace CoJoin{
    bool BloomFilter::insertItems(const std::vector<std::vector<block>>&hashs, const std::vector<u32>& targetVal){
        int numItems=hashs.size();
        if(numItems==0){
            std::cout<<"hashs has no item"<<std::endl;
            return false;
        }
        if(targetVal.size()!=numItems){
            std::cout<<"the num of targetval is incorrect"<<std::endl;
            return false;
        }
        int numPos=hashs[0].size();
        for(int i=0;i<numItems;++i){
            u32 finalShare=targetVal[i];
            //std::cout<<"the finalshare is: "<<finalShare<<std::endl;
            int slot=-1;
            for(int j=0;j<numPos;++j){
                int pos=hashQueryPos(hashs[i][j]);
                if(mBF_[pos]==0){
                    if(slot==-1){
                        slot=pos;
                    }else{
                        u32 val=mPrng_.GetU32();
                        while(!val){
                             val=mPrng_.GetU32();                  
                        }
                        mBF_[slot] = val;  
                        //std::cout<<"write "<< (int)val<<" in "<< slot<<std::endl;        
                       finalShare -= mBF_[slot];
                       //std::cout<<"the finalShare is reduced to: "<<(int)finalShare<<std::endl;
                       if(slot != pos){
                         slot=pos;
                       }else{
                        finalShare -= mBF_[slot];
                        slot = -1;
                       }      
                    }
                }else{
                    finalShare -= mBF_[pos];
                    //std::cout<<"pos "<<pos<<" is occupied"<<std::endl;
                    //std::cout<<"the finalShare is reduced to: "<<(int)finalShare<<std::endl;
                }
            }
            if(slot!=-1){
                mBF_[slot] = finalShare;
                //std::cout<<"write "<< (int)finalShare<<" in "<< slot<<" this is the final"<<std::endl;
            }else{
                //std::cout<<"insert BF failed"<<std::endl;
                return false;          
            }
        }
        return true;  
    }

    bool BloomFilter::insertItem(const std::vector<block>&hashs, const u32& targetVal){
        return insertItems({hashs},{targetVal});
    }

    size_t BloomFilter::hashQueryPos(const block& hashitem){
        auto p = reinterpret_cast<const u64*>(&hashitem);
        // uint64_t v0 = p[0], v1 = p[1];
        // uint64_t mixed = (v0 ^ (v1 * 0x9e3779b97f4a7c15ULL));
       return (*p)%mLength_;
    }

    u32 BloomFilter::queryVal(const std::vector<block>&hashs){
        u32 v=0;
        for(int i=0;i<hashs.size();++i){
            auto idx = hashQueryPos(hashs[i]);
            v+=mBF_[idx];
            //std::cout<<"pos: "<<idx<<" val: "<<(int)mBF_[idx]<<std::endl;
        }
        return v;
    }

    void BloomFilter::fillEmptyBin(){
        for(auto &v:mBF_){
            if(!v){
                v=mPrng_.GetU32();
            }
        }
    }
}