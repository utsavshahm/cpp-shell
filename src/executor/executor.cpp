#include "executor.hpp"
#include "helpers/helpers.hpp"
#include <bits/stdc++.h>
#include <sys/wait.h>
#include <unistd.h>

using namespace std; 

bool execute_command(vector<string>& cmd){
    string exe = cmd[0];
    bool no_path_check = false;  
    if(exe.find('/') != string::npos){
        no_path_check = true; 
    }

    string res = ""; 
    if(!no_path_check){
        res = has_permission(exe, "execute");
    }
    vector<char*> v; 
    for(auto& it : cmd) {
        v.push_back(const_cast<char*>(it.c_str()));  
    }
    v.push_back(nullptr);
    
    if(no_path_check || !res.empty()){
        int pid = fork(); 
        if (pid == -1) {
            perror("fork");
            return false;
        }

        if (pid == 0) {
            string full_path = ""; 
            if(no_path_check){
                full_path = exe; 
            }
            else{
                full_path = res + "/" + exe; 
            }
            execv(full_path.c_str(), v.data()); 

            _exit(EXIT_FAILURE); 
        } else {
            int status;
            waitpid(pid, &status, 0);

            if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
                return true;
            }
            return false;
        }
    }
    return false; 
}