//commands.cpp
#include <iostream>
#include <string>
#include <filesystem> //lib from windows helps with dealing with files and pathes
#include <fstream> //we used this lib to deal and create files 
#include "commands.h"
using namespace std;
namespace fs = filesystem; 
namespace Commands {

 void echo(const string& text){ cout<<text<<endl;  }//this substr function skips the first 4 indeces so we dont print echo


 void clear (){system("cls");} // system "cls " is a built in in windows that clear the shell


 void pwd (){cout<<fs::current_path()<<endl;}


 void makeDirectory(const string& name) { fs::create_directory(name);}


 void change(const string& path) {
    
    fs::current_path(path.substr(3));}


 void createfile (const string & name ){ofstream file (name.substr(6));if (file.is_open()){file.close();return;} else {cout<<"error";}}


 void list (){for (const auto& entry : fs::directory_iterator(fs::current_path())) {cout << entry.path().filename().string() << endl;} }//range based loop


 void del (const string & name ){if (fs::exists(name.substr(3))) {fs::remove_all(name.substr(3));}}


 void cat(const string& name) {string filename = name.substr(4);if (fs::exists(filename)) {ifstream file(filename);string line;while (getline(file, line)) {


cout << line << '\n';}}
else cout<<"This file doesnot exist";} //getline here read the file and store each line in the variable line 
 
void WOV(const string& text)
{
    size_t pos1 = text.find(" ", 4);

    if (pos1 == string::npos)
        return;

    string filename = text.substr(4, pos1 - 4);

    ofstream file(filename);

    if (!file.is_open())
        return;

    file << text.substr(pos1 + 1);
}


}
