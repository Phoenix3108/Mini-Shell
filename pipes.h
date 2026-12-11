#ifndef PIPES_H
#define PIPES_H

#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

// Runs a pipeline with any number of commands: cmd1 | cmd2 | ... | cmdN
void executePipe(vector<string>& tokens)
{
    // 1. split the tokens into separate commands at every "|"
    vector<vector<string>> commands;
    vector<string> current;
    for(int i=0;i<tokens.size();i++)
    {
        if(tokens[i]=="|")
        {
            commands.push_back(current);
            current.clear();
        }
        else
            current.push_back(tokens[i]);
    }
    commands.push_back(current);

    // every command between pipes must have at least one word (catches "ls |" or "| wc")
    for(int i=0;i<commands.size();i++)
    {
        if(commands[i].empty())
        {
            cerr<<"myshell: syntax error near '|'"<<endl;
            return;
        }
    }

    int n=commands.size();
    vector<pid_t> pids;
    int prev_read=-1;   // read end of the pipe coming from the previous command

    // 2. start each command, connecting it to its neighbours with pipes
    for(int i=0;i<n;i++)
    {
        int pipefd[2];
        bool has_next=(i<n-1);
        if(has_next && pipe(pipefd)<0)
        {
            perror("pipe");
            break;
        }

        pid_t pid=fork();
        if(pid==0)
        {
            // child: stdin comes from the previous command (if any)
            if(prev_read!=-1)
            {
                dup2(prev_read,STDIN_FILENO);
                close(prev_read);
            }
            // child: stdout goes to the next command (if any)
            if(has_next)
            {
                close(pipefd[0]);
                dup2(pipefd[1],STDOUT_FILENO);
                close(pipefd[1]);
            }
            vector<char*> args;
            for(int j=0;j<commands[i].size();j++)
                args.push_back(&commands[i][j][0]);
            args.push_back(nullptr);
            execvp(args[0],args.data());
            cerr<<"myshell: command not found: "<<commands[i][0]<<endl;
            _exit(1);
        }
        else if(pid<0)
        {
            perror("fork");
            break;
        }

        // parent: close the pipe ends it no longer needs
        if(prev_read!=-1)
            close(prev_read);
        if(has_next)
        {
            close(pipefd[1]);
            prev_read=pipefd[0];
        }
        else
            prev_read=-1;
        pids.push_back(pid);
    }
    if(prev_read!=-1)
        close(prev_read);

    // 3. wait for exactly the processes in this pipeline
    for(int i=0;i<pids.size();i++)
        waitpid(pids[i],nullptr,0);
}


#endif