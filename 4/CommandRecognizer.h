#pragma once
#include <string>
using namespace std;

class CommandRecognizer
{
public:
    string listen();
    string recognize(string input);
};
