    #include <iostream>
    #include <string>
    #include <vector>
    #include "parser.h"
    #include "executor.h"
    #include "builtins.h"
    #include "pipes.h"
    using namespace std;

    int main() {
        string input;
        while(true) {
            cout << "myshell> ";
            getline(cin, input);
            if(input == "exit") break;
            auto [tokens,flag]=parseInput(input);
            if(tokens.empty())continue;
            if(flag)executePipe(tokens);
            if(!flag && !isBuiltin(tokens))
                executeCommand(tokens);
        }
        return 0;
    }