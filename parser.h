#ifndef PARSER_H
#define PARSER_H

#include <sstream>
#include <vector>
#include <string>
using namespace std;
pair<vector<string>,int> parseInput(string input)
{
    // string input="ls -la";
    vector<string> tokens;
    stringstream ss(input);
    string token;
    bool flag=0;
    while(ss>>token)
    {
        if(token=="|")flag=1;
        tokens.push_back(token);
    }
    return {tokens,flag};
}


#endif