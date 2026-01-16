#include <iostream>
#include <string>
#include <list>
#include "../../main/src/helloworld/Greeter.cpp"// "helloworld/Greeter.cpp"
#ifndef WAVFLIE
#include "../../main/src/audio/models/wav-file.cpp"
#endif
#include "../../main/src/file-loader.cpp"
using namespace std;

class TestResult {
    public:
    string name { "test" };
    bool passed { false };
};

bool test_greeter();
bool test_wav();

list<TestResult> runTests() {
    list<TestResult> results;
    results.push_back({"greeter", test_greeter()});
    results.push_back({"wav", test_wav()});
    return results;
}

void printResults(list<TestResult> results) {
    for (TestResult r : results)
    {
        cout << r.name << ": " << r.passed << endl;
    }
}

int main() {
    cout << "Running Tests:" << endl;

    list<TestResult> results = runTests();
    printResults(results);

    return 0;
}

bool test_greeter() {
    Greeter defaultgreeter;
    Greeter initializedgreeter { "Hello" };
    return defaultgreeter.word == "hi" && initializedgreeter.word == "Hello";
}

bool test_wav() {
    FileLoader* loader = new FileLoader();
    WavFile* file = loader->load("C:/Users/Kris/home/c++/assisted-speech/test/resoruces/hello-world.wav");
    return file->duration() > 0;
}
