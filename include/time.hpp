#ifndef TIME_HPP
#define TIME_HPP

struct Clock {
    double total;
    double dt;
    bool paused;

    Clock();
    void tick(double frame_duration);
};

#endif
