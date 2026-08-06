#include <iostream>
#include "SIPMessage.h"

using namespace std;

SIPMessage::SIPMessage(
    string method,
    string from,
    string to)
{
    this->method = method;
    this->from = from;
    this->to = to;
}

void SIPMessage::printMessage()
{
    cout << from
        << " -> "
        << method
        << " -> "
        << to
        << endl;
}