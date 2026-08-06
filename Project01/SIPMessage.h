#pragma once
#include <string>

using namespace std;

class SIPMessage
{
private:
    string method;
    string from;
    string to;

public:
    SIPMessage(
        string method,
        string from,
        string to
    );

    void printMessage();
};