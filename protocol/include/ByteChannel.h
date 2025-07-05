#pragma once
#include<queue>
#include<vector>
#include"../../Common/include/Defines.h"
#include<mutex>
#include<condition_variable>
namespace CoJoin
{
    class Queue{
        public:
        void push(std::vector<u8> &data){
            mMtx_.lock();
            mChl_.push(std::move(data));
            mCommunication += data.size();
            mMtx_.unlock();
            mCv_.notify_one();
        }

        std::vector<u8> pop(){
            std::unique_lock<std::mutex>lock(mMtx_);
            mCv_.wait(lock,[this]{return !this->mChl_.empty();});
            auto data = mChl_.front();
            mChl_.pop();
            return data;
        }

        u64 GetTotalCommunication(){
            return mCommunication;
        }
        private:
        std::queue<std::vector<u8>> mChl_;
        std:: mutex mMtx_;
        std::condition_variable mCv_;
        u64 mCommunication;
    };

    class EndPoint{
        public:
        EndPoint(Queue * q1, Queue *q2): mSendQ(q1), mRecvQ(q2){};
        EndPoint(const EndPoint & other): mSendQ(other.mSendQ), mRecvQ(other.mRecvQ){}  
        EndPoint(EndPoint && other): mSendQ(other.mSendQ), mRecvQ(other.mRecvQ){
            other.mSendQ = nullptr;
            other.mRecvQ = nullptr;
        }
        EndPoint& operator=(EndPoint & other) = delete;
        ~EndPoint(){};
        void Send(std::vector<u8>& data){
            mSendQ->push(data);
        } 
        std::vector<u8> Recv(){
            return mRecvQ->pop();
        }
        private:
        Queue * mSendQ;
        Queue * mRecvQ;
    };

    class ByteChannel{
        public:
            EndPoint GetEndPointA(){
                return EndPoint(&mChl_1,&mChl_2);
            }

            EndPoint GetEndPointB(){
                return EndPoint(&mChl_2,&mChl_1);
            }

            u64 GetTotalCommunication(){
                return mChl_1.GetTotalCommunication() + mChl_2.GetTotalCommunication();
            }

        private:
        u64 mCommunication;
        Queue mChl_1;
        Queue mChl_2;        
    };
} // namespace CoJoin
