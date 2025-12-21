#include "timer.h"

#ifdef _WIN32
Timer::Timer() {
    QueryPerformanceFrequency(&freq);
}

void Timer::start() {
    QueryPerformanceCounter(&start_time);
}

double Timer::elapsed() {
    LARGE_INTEGER end_time;
    QueryPerformanceCounter(&end_time);
    return double(end_time.QuadPart - start_time.QuadPart) / freq.QuadPart;
}
#else
Timer::Timer() {
    // Конструктор не требует инициализации для Unix версии
}

void Timer::start() {
    gettimeofday(&start_time, NULL);
}

double Timer::elapsed() {
    struct timeval end_time;
    gettimeofday(&end_time, NULL);
    return (end_time.tv_sec - start_time.tv_sec) +
           (end_time.tv_usec - start_time.tv_usec) * 1e-6;
}
#endif
