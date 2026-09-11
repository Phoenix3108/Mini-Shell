#ifndef PIPES_H
#define PIPES_H

#include <iostream>
#include <string> 
#include <vector>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

void executePipe(vector<string>& tokens)
{
    vector<char*> args1,args2;
    int pipefd[2];
    pipe(pipefd);
    bool flag=0;
    for(auto& token:tokens)
    {
        if(token=="|")
        {
            flag=1;continue;
        }
        if(flag==0)args1.push_back(&token[0]);
        else args2.push_back(&token[0]);
    }
    args1.push_back(nullptr);
    args2.push_back(nullptr);
    int pid1=fork(); 
    if(pid1==0)
    {
        close(pipefd[0]);
        dup2(pipefd[1],STDOUT_FILENO);
        execvp(args1[0],args1.data());
        exit(1);
        close(pipefd[1]);
    }
    int pid2=fork();
    if(pid2==0)
    {
        close(pipefd[1]);
        dup2(pipefd[0],STDIN_FILENO);
        execvp(args2[0],args2.data());
        exit(1);
        close(pipefd[0]);
    }
    close(pipefd[0]);
    close(pipefd[1]);
    wait(nullptr);
    wait(nullptr);
}


#endif