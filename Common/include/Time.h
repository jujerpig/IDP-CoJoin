#pragma once
#include <chrono>
#include <vector>
#include <string>
#include <ostream>
namespace CoJoin{
    class Time{
        typedef std::chrono::system_clock::time_point time_unit;
        public:
        Time(): mStartTime_(Time::time_unit::clock::now()){};
        void setTimePoint(std::string msg);
        friend std::ostream& operator<<(std::ostream &out, Time timer);
        private:
        time_unit mStartTime_;
        std::vector<std::pair<time_unit,std::string>> mTimePoints_;
    };
}