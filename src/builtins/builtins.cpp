#include "builtins.hpp"
#include "helpers/helpers.hpp"
#include <bits/stdc++.h>
#include <filesystem>
using namespace std; 
namespace fs = std::filesystem;

set<string> builtins = {"type", "echo", "exit", "pwd", "cd"};

void builtin_echo(vector<string>& cmd){
    for(int i=1; i<cmd.size(); i++){
        cout<<cmd[i]<<' '; 
    }
    cout<<endl; 
}

void builtin_pwd(vector<string>& cmd){
    string cwd = fs::current_path().string();
    cout<<cwd<<endl; 
}

void builtin_type(vector<string>& cmd){
    if(cmd.size() > 2){
        cout<<"invalid command!"<<endl; 
        return; 
    } 
    string command = cmd[1]; 
    if(builtins.find(command) != builtins.end()){
        cout<<command<<" is a shell builtin"<<endl; 
    }
    else{
        string res = has_permission(command, "execute"); 
        if(!res.empty()){
            cout<<command<<" is "<<res<<"/"<<command<<endl; 
        }
        else{
            cout<<command<<": not found"<<endl; 
        }
    }

}

void builtin_cd(vector<string>& cmd){
    string dir = cmd[1]; 

    if(dir == "~"){
        // home dir is need to be referred to. 
        const char* home = getenv("HOME");
        if(home!=nullptr){
            dir = home; 
        }
    }
    try{
        fs::current_path(fs::path(dir)); 
    }
    catch(const std::exception& e){
        cout<<"cd: "<<dir<<": No such file or directory"<<endl; 
    }
    
}
