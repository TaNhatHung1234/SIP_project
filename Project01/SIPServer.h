#pragma once

#include <map>
#include <string>
#include "User.h"

using namespace std;

class SIPServer
{
private:
    map<string, User> users;

public:
    void addUser(User user);

    bool userExists(string name);

    User* getUser(string name);
};