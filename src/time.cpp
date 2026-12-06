#include "../include/time.hpp"


Clock::Clock(): total(0), dt(0), paused(false) {}
void Clock::tick(double frame_duration) {
    if(paused)
        return;
    total += frame_duration;
    dt = frame_duration;
}
