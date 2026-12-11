#include <iostream>
#include <string>
#include <vector>
#include <sys/wait.h>
#include "parser.h"
#include "executor.h"
#include "builtins.h"
#include "pipes.h"
using namespace std;

int main() {
    string input;
    while(true) {
        // reap any background jobs that have finished, without blocking
        while(waitpid(-1, nullptr, WNOHANG) > 0) {}

        cout << "myshell> ";
        if(!getline(cin, input)) break;   // Ctrl+D (end of input) exits cleanly
        if(input == "exit") break;
        pair<vector<string>,int> parsed = parseInput(input);
        vector<string> tokens = parsed.first;
        bool hasPipe = parsed.second;
        if(tokens.empty()) continue;
        if(hasPipe)
            executePipe(tokens);
        else if(!isBuiltin(tokens))
            executeCommand(tokens);
    }
    return 0;
}