#ifndef EXECUTOR_H
#define EXECUTOR_H
#include <iostream>
#include <string>
#include <vector> 
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

using namespace std;

void executeCommand(vector<string> &tokens)
{
    vector<char*> args;
    string infile="",outfile="";
    for(int i=0;i<tokens.size();i++)
    {
        if(tokens[i]==">")
        {
            outfile=tokens[i+1];i++;
        }
        else if(tokens[i]=="<")
        {
            infile=tokens[i+1];i++;
        }
        else 
            args.push_back(&tokens[i][0]);
    }
    bool background=false;
    if(tokens.back()=="&")
    {
        background=true;
        args.pop_back();
        tokens.pop_back();
    }
    args.push_back(nullptr);
    pid_t pid=fork();
    if(pid==0)
    {
        //child process
        if(!outfile.empty())
        {
            int fd = open(outfile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        if(!infile.empty())
        {
            int fd = open(infile.c_str(), O_RDONLY);
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        execvp(args[0],args.data());
        cout << "myshell: command not found: " << tokens[0] << endl;
        exit(1);  // kill child if exec fails
    }
    else if(pid>0)
    {       
        //parent process
        if(!background)
            wait(nullptr);
        else 
            cout<<pid<<endl;
    }
    else 
    {
        cout<<"Fork failed\n";
    }
}



#endif
