#include <iostream>
#include "User.h"
#include "CallSession.h"
#include "SIPServer.h"

using namespace std;

int main()
{
    SIPServer server;

    server.addUser(User("Alice"));
    server.addUser(User("Bob"));
    server.addUser(User("Charlie"));

    User alice("Alice");
    alice.registerUser();

    int choice;
    string calleeName;

    do
    {
        cout << "\n==================================\n";
        cout << "        SIP SIMULATOR\n";
        cout << "==================================\n";

        cout << "1. Call User\n";
        cout << "2. Exit\n";

        cout << "\nChoice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            cout << "\nEnter callee name: ";
            cin >> calleeName;

            cout << "\nAlice          SIP Server\n\n";
            cout << "INVITE ------------->\n";

            if (!server.userExists(calleeName))
            {
                cout << "<------------- 404 Not Found\n";
                cout << "\n===== CALL FAILED =====\n";

                break;
            }

            User callee(calleeName);

            CallSession session(alice, callee);

            session.startCall();
            session.ringing();

            cout << "\n";
            cout << "1. Answer\n";
            cout << "2. Reject\n";
            cout << "3. Timeout\n";

            int action;
            cin >> action;

            if (action == 1)
            {
                session.answer();

                cout << "\nPress 1 to End Call : ";

                int bye;
                cin >> bye;

                if (bye == 1)
                {
                    session.endCall();
                }
            }
            else if (action == 2)
            {
                cout << "\nAlice                     "
                    << calleeName << "\n\n";

                cout << "<------------------- 603 Decline\n";

                cout << "\n===== CALL REJECTED =====\n";
            }
            else if (action == 3)
            {
                cout << "\nAlice                     "
                    << calleeName << "\n\n";

                cout << "<------------------- 408 Request Timeout\n";

                cout << "\n===== NO ANSWER =====\n";
            }

            break;
        }

        case 2:
            cout << "\nExiting...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 2);

    return 0;
}