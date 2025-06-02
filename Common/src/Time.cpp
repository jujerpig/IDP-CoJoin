#include "../include/Time.h"

namespace CoJoin{
    void Time::setTimePoint(std::string msg)
    {
        mTimePoints_.push_back({time_unit::clock::now(),msg});
    }

    std::ostream& operator<<(std::ostream &out, Time timer){
        int idx=0;
        auto last = timer.mStartTime_;
        for(auto &tp : timer.mTimePoints_){
            auto & tmp_time = tp.first;
            auto & msg = tp.second;
            auto step_time = std::chrono::duration_cast<std::chrono::milliseconds>(tmp_time - last).count();
            auto total_time = std::chrono::duration_cast<std::chrono::milliseconds>(tmp_time - timer.mStartTime_).count();
            out<<'['<<idx<<"]:  "<<msg<<": "<<"+"<<step_time<<"ms, "<<" total time: "<<total_time<<"ms"<<std::endl;
            idx++;
        }
        return out;
    }
}