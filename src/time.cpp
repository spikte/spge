#include "../include/time.hpp"


Clock::Clock(): total(0), dt(0), paused(false), speed(1.0) {}
void Clock::tick(double frame_duration) {
    if(paused) {
        dt = 0;
        return;
    }
    total += speed * frame_duration;
    dt = speed * frame_duration;
}
