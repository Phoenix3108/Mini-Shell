#ifndef BUILTINS_H
#define BUILTINS_H
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>

using namespace std;

bool isBuiltin(vector<string>& tokens)
{
    if(tokens[0] == "cd")
    {
        string path;
        if(tokens.size() < 2)
        {
            // plain "cd" goes to the home directory, like bash
            char* home = getenv("HOME");
            if(home == nullptr)
            {
                cerr << "cd: HOME not set" << endl;
                return true;
            }
            path = home;
        }
        else
            path = tokens[1];

        if(chdir(path.c_str()) != 0)
            perror(("cd: " + path).c_str());
        return true;
    }
    else if(tokens[0] == "help")
    {
        cout << "Builtin commands:" << endl;
        cout << "  cd [path]  - change directory (no path = home)" << endl;
        cout << "  help       - show this message" << endl;
        cout << "  exit       - exit the shell" << endl;
        cout << "\nAll standard Linux commands are also supported." << endl;
        cout << "Examples: ls, pwd, echo, grep, cat, mkdir, rm" << endl;
        return true;
    }
    return false;
}

#endif