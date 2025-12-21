#ifndef TIMER_H
#define TIMER_H

#ifdef _WIN32
    #include <windows.h>
#else
    #include <sys/time.h>
    #include <cstdlib>
#endif

class Timer {
public:
    Timer();
    void start();
    double elapsed();

private:
#ifdef _WIN32
    LARGE_INTEGER freq, start_time;
#else
    struct timeval start_time;
#endif
};

#endif // TIMER_H
