#define _CRT_SECURE_NO_WARNINGS
#include "Logger.h"
#include <fstream>
#include <ctime>


void Logger::log(string message)
{
    ofstream file("sip_log.txt", ios::app);

    if (file.is_open())
    {
        time_t now = time(0);

        file << "[" << ctime(&now) << "] "
            << message
            << endl;

        file.close();
    }
}