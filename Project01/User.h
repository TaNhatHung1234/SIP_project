#pragma once
#include <string>

using namespace std;

class User
{
private:
    string name;
    bool registered;
    bool busy;

public:
    User();
    User(string name);

    void registerUser();

    string getName();

    bool isRegistered();

    bool isBusy();

    void setBusy(bool status);
};