#ifndef TIME_HPP
#define TIME_HPP

struct Clock {
    double total;
    double dt;
    bool paused;
    float speed;

    Clock();
    void tick(double frame_duration);
};

#endif
