
#include <string>
#include <iostream>
#include "segment.cpp"

#define WAVFLIE
using namespace std;

class WavFile {
    public:
    string fileName;
    Segment audio[5];// audio recording represented by ordered sequence of segments
    int sampleRate { 1000 };// samples per second

    /// @return duration of wav file in seconds
    int duration() {
        double numSamples = 0;
        for (Segment seg : audio) {
            numSamples += seg.length / __SIZEOF_INT__;
        }
        return numSamples / sampleRate;
    }
};