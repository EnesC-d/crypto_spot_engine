#pragma once

#include <chrono>
#include "core/types.h"

//Logical clock is used by sequencer, matching engine
//Real time: Journal flush policy

namespace engine::core{
    class LogicalClock{
    public:
        Timestamp next() noexcept{return ++current_;}
        Timestamp current() noexcept{return current_;}
        void reset() noexcept {current_ = 0;}

        inline Timestamp now_ns() noexcept{
            return steady_timestamp_now();
        }
    

    private:
        Timestamp current_{0};
    
        inline Timestamp steady_timestamp_now(){
            const auto now = std::chrono::steady_clock::now().time_since_epoch();
             return static_cast<Timestamp>(
                std::chrono::duration_cast<std::chrono::nanoseconds>(now).count()
             );
        }
    };
}

