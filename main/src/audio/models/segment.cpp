#include <iostream>
class Segment {
    public:
    int samples[1000];//segment is default 1 second long with 1000 samples per second (1/ms)
    int length = 0;
};