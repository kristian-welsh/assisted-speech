#include <iostream>
#include <string>
#include <list>
#include "../../main/src/helloworld/Greeter.cpp"// "helloworld/Greeter.cpp"
using namespace std;

class TestResult {
    public:
    string name { "test" };
    bool passed { false };
};

bool test_greeter();

list<TestResult> runTests() {
    list<TestResult> results;
    results.push_back({"greeter", test_greeter()});
    return results;
}

void printResults(list<TestResult> results) {
    for (TestResult r : results)
    {
        cout << r.name << ": " << r.passed << endl;
    }
}

bool test_greeter() {
    Greeter defaultgreeter;
    Greeter initializedgreeter { "Hello" };
    return defaultgreeter.word == "hi" && initializedgreeter.word == "Hello";
}

int main() {
    cout << "Running Tests:" << endl;

    list<TestResult> results = runTests();
    printResults(results);

    return 0;
}
