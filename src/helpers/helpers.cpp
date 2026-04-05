#include "helpers.hpp"
#include <bits/stdc++.h>
#include <sstream>
#include <filesystem>
using namespace std;

namespace fs = std::filesystem; 

vector<string> get_dirs(){
  const char* path_var = getenv("PATH"); 
  vector<string> dirs;
  if(path_var!= nullptr){
    string path = path_var; 
    stringstream ss(path); 
    string seg; 
    while(getline(ss, seg, ':')){
      // I have got segment
      string dir = seg; 
      dirs.push_back(dir); 
    }
  }
  return dirs; 
}

string has_permission(string cmd, string permission){
    vector<string> pathdirs = get_dirs();

    auto check_perms = [&](fs::path file){
        fs::perms p; 
        if(permission == "read") p = fs::perms::owner_read; 
        else if(permission == "write") p = fs::perms::owner_write; 
        else if(permission == "execute") p = fs::perms::owner_exec; 
        else if(permission == "all") p = fs::perms::owner_all; 

        return (fs::status(file).permissions() & p) != fs::perms::none; 
    };
    for(auto dir: pathdirs){
        bool found = false; 
        string p = ""; 
        fs::path pa = fs::path(dir) / (cmd);
        if(fs::exists(pa)){
            if(check_perms(pa)) return dir; 
        } 
    }
    return ""; 
 
}