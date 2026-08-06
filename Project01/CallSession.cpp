#include <iostream>
#include "CallSession.h"
#include "Logger.h"

using namespace std;

CallSession::CallSession(
    User caller,
    User callee)
    : caller(caller),
    callee(callee)
{
    state = CallState::IDLE;
}

void CallSession::showState()
{
    switch (state)
    {
    case CallState::IDLE:
        cout << "State: IDLE" << endl;
        break;

    case CallState::INVITING:
        cout << "State: INVITING" << endl;
        break;

    case CallState::RINGING:
        cout << "State: RINGING" << endl;
        break;

    case CallState::ESTABLISHED:
        cout << "State: ESTABLISHED" << endl;
        break;

    case CallState::TERMINATED:
        cout << "State: TERMINATED" << endl;
        break;
    }
}

void CallSession::startCall()
{
    if (state != CallState::IDLE)
    {
        cout << "Invalid State!" << endl;
        return;
    }

    state = CallState::INVITING;

    cout << "INVITE ------------------->" << endl;

    Logger::log("INVITE");
}

void CallSession::ringing()
{
    if (state != CallState::INVITING)
    {
        cout << "Invalid State!" << endl;
        return;
    }

    state = CallState::RINGING;

    cout << "\n";
    cout << "Alice                     Bob\n\n";
    cout << "<------------------- 180 Ringing\n";

    showState();
    Logger::log("180 Ringing");
}

void CallSession::answer()
{
    if (state != CallState::RINGING)
    {
        cout << "Invalid State!" << endl;
        return;
    }

    state = CallState::ESTABLISHED;

    cout << "\n";
    cout << "Alice                     Bob\n\n";
    cout << "<------------------- 200 OK\n";
    cout << "ACK ---------------------->\n";

    cout << "\n===== CALL ESTABLISHED =====\n";

    showState();
    Logger::log("200 OK");
    Logger::log("ACK");
}

void CallSession::endCall()
{
    if (state != CallState::ESTABLISHED)
    {
        cout << "No Active Call!" << endl;
        return;
    }

    state = CallState::TERMINATED;

    cout << "\n";
    cout << "Alice                     Bob\n\n";
    cout << "BYE ---------------------->\n";
    cout << "<------------------- 200 OK\n";

    cout << "\n===== CALL TERMINATED =====\n";

    showState();
}