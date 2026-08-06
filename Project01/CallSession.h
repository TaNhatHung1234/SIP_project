#pragma once

#include "User.h"
#include "CallState.h"

class CallSession
{
private:
    User caller;
    User callee;

    CallState state;

public:
    CallSession(
        User caller,
        User callee
    );

    void startCall();

    void ringing();

    void answer();

    void endCall();

    void showState();
};