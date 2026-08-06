#include "User.h"

User::User()
{
    name = "";
    registered = false;
    busy = false;
}

User::User(string name)
{
    this->name = name;
    registered = false;
    busy = false;
}

void User::registerUser()
{
    registered = true;
}

string User::getName()
{
    return name;
}

bool User::isRegistered()
{
    return registered;
}

bool User::isBusy()
{
    return busy;
}

void User::setBusy(bool status)
{
    busy = status;
}