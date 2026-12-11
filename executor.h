#ifndef EXECUTOR_H
#define EXECUTOR_H
#include <iostream>
#include <string>
#include <vector>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

using namespace std;

void executeCommand(vector<string> &tokens)
{
    // a trailing "&" means run in the background; remove it before parsing the rest
    bool background=false;
    if(tokens.back()=="&")
    {
        background=true;
        tokens.pop_back();
        if(tokens.empty()) return;
    }

    vector<char*> args;
    string infile="",outfile="";
    for(int i=0;i<tokens.size();i++)
    {
        if(tokens[i]==">" || tokens[i]=="<")
        {
            if(i+1>=tokens.size())
            {
                cerr<<"myshell: missing file name after '"<<tokens[i]<<"'"<<endl;
                return;
            }
            if(tokens[i]==">") outfile=tokens[i+1];
            else infile=tokens[i+1];
            i++;
        }
        else
            args.push_back(&tokens[i][0]);
    }
    if(args.empty())
    {
        cerr<<"myshell: no command given"<<endl;
        return;
    }
    args.push_back(nullptr);

    pid_t pid=fork();
    if(pid==0)
    {
        //child process
        if(!outfile.empty())
        {
            int fd = open(outfile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if(fd<0)
            {
                perror(outfile.c_str());
                _exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        if(!infile.empty())
        {
            int fd = open(infile.c_str(), O_RDONLY);
            if(fd<0)
            {
                perror(infile.c_str());
                _exit(1);
            }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        execvp(args[0],args.data());
        cerr << "myshell: command not found: " << args[0] << endl;
        _exit(1);  // kill child if exec fails
    }
    else if(pid>0)
    {
        //parent process
        if(!background)
            waitpid(pid,nullptr,0);   // wait for this command only, not an old background job
        else
            cout<<"[pid] "<<pid<<endl;
    }
    else
    {
        perror("fork");
    }
}



#endif