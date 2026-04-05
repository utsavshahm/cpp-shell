#include "builtins/builtins.hpp"
#include "helpers/helpers.hpp"
#include "executor/executor.hpp"
#include <bits/stdc++.h>
#include <sstream>
using namespace std;

vector<string> get_cmd(string& s){
  vector<string> cmd; 
  string command = ""; 

  int n = s.size(); 
  bool single_quote = false; 
  bool finish_last_word = false;
  for(int i=0; i<n; i++){
    if(s[i] == '\''){
      if(single_quote){
        // it is end quote, push command to container
        if(!command.empty()){
          if(finish_last_word || cmd.size() <= 1){
            cmd.push_back(command); 
          }
          else{
            if(cmd.size() > 1){
              string last_command = cmd.back(); 
              cmd.pop_back(); 
              cmd.push_back(last_command + command); 
            }
          }
        }
        command = ""; 
        single_quote = false;
      }
      else{
        single_quote = true; 
      }
    }
    else if(s[i] == ' '){
      if(single_quote) command+=' '; 
      else{
        if(!command.empty()){
          cmd.push_back(command); 
          finish_last_word = false; 
          command = ""; 
        }
        else{
          finish_last_word = true; 
        }
      } 
    }
    else{ 
      command.push_back(s[i]); 
    }
  }

  if(!command.empty()){
    cmd.push_back(command); 
  }

  return cmd; 
}

int main(){
  // Flush after every std::cout / std:cerr
  cout << unitbuf;
  cerr << unitbuf;

  while (true){
    cout << "$ ";
    string s;
    getline(cin, s); 

    vector<string> cmd = get_cmd(s); 
    string command = cmd[0]; 
    
    if(command == "exit"){
      break;
    }
    else if(command == "type"){
      builtin_type(cmd); 
    }
    else if(command == "echo"){
      builtin_echo(cmd); 
    }
    else if(command == "pwd"){
      builtin_pwd(cmd); 
    }
    else if(command == "cd"){
      builtin_cd(cmd); 
    }
    else{
      bool done = execute_command(cmd);
      if(!done){
        cout<<s<<": command not found"<<endl; 
      } 
    }
  }
}


// ../hello/../nice: pwd -> pwd_back -> pwd_back/hello -> pwd_back -> pwd_back/nice = ../nice