#include "SIPServer.h"

void SIPServer::addUser(User user)
{
    users[user.getName()] = user;
}

bool SIPServer::userExists(string name)
{
    return users.find(name) != users.end();
}

User* SIPServer::getUser(string name)
{
    auto it = users.find(name);

    if (it != users.end())
    {
        return &(it->second);
    }

    return nullptr;
}