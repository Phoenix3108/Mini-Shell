#ifndef BUILTINS_H
#define BUILTINS_H
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>

using namespace std;

bool isBuiltin(vector<string>& tokens)
{
    if(tokens[0] == "cd")
    {
        chdir(tokens[1].c_str());
        return true;
    }
    else if(tokens[0] == "help")
    {
        cout << "Builtin commands:" << endl;
        cout << "  cd <path>  - change directory" << endl;
        cout << "  help       - show this message" << endl;
        cout << "  exit       - exit the shell" << endl;
        cout << "\nAll standard Linux commands are also supported." << endl;
        cout << "Examples: ls, pwd, echo, grep, cat, mkdir, rm" << endl;
        return true;
    }
    return false;
}

#endif