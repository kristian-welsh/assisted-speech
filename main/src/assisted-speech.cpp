#include <iostream>
#include "helloworld/Greeter.cpp"
using namespace std;

int main() {
    Greeter english_greeter;
    //Greeter english_greeter { "Hello" };
    cout << english_greeter.word << " World!" << endl;
    return 0;
}