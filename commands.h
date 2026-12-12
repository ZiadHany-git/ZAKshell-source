//commands.h
#pragma once

#include <string>
using namespace std;
namespace Commands {
    void echo(const string& text);

    void clear();

    void pwd();

    void change(const string& path);

    void makeDirectory(const string& name);

    void createfile (const string & name);

    void list ();

    void del (const string & name);

    void cat (const string & name);

    void WOV (const string & text);
    

}
