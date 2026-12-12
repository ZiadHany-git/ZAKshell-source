//main
#include "raylib.h"
#include <iostream>
#include <string>
#include<filesystem>
#include <vector> //we used vector to store the input commands and words so we can display them on the screen (just for displaying)
                  // we didn't used simplr arrays  because we dont know the number of commands that will be typed
#include <sstream> // essentially for displaying the out put and dealing with strings 
#include <algorithm> //we used this liberary to precess on some data like the method we are doing auto scrolling 
using namespace std;
namespace fs = filesystem; 
#include "commands.h"

int main()
{
    InitWindow(1205, 771, "ZAKshell");
    InitAudioDevice();

    Sound welcomeSound = LoadSound("G:/projects vs code/Zshell/src/Welcom.mp3");    //! preparing the sounds used in the code 
    PlaySound(welcomeSound);
    Sound success = LoadSound("G:/projects vs code/Zshell/src/success.mp3");
    Sound lostlife = LoadSound("G:/projects vs code/Zshell/src/you just lost a life.mp3");
    Sound increase = LoadSound ("G:/projects vs code/Zshell/src/your level has increased.mp3");
    Sound incorrect = LoadSound ("G:/projects vs code/Zshell/src/incorrect command.mp3");
    Sound Almostdie = LoadSound("G:/projects vs code/Zshell/src/I think you almost died.mp3");
    SetWindowPosition(100, 100);
    SetWindowState(FLAG_WINDOW_TOPMOST);
    SetTargetFPS(60);

    Texture2D background = LoadTexture("trans.png");
    if (background.id == 0)
    {
        CloseWindow();
        return 1;
    }

    int fontSize = 20;
    Font monoFont = LoadFontEx("consola.ttf", fontSize * 2, nullptr, 0);  //! for fonts and the ASCII logo 
    if (monoFont.texture.id == 0)
    {
        monoFont = GetFontDefault();
    }
    SetTextureFilter(monoFont.texture, TEXTURE_FILTER_BILINEAR);

    int score = 0;   //! initial values for our three numbers 
    int lives = 5;
    int level = 1;

    string input;
    vector<string> outputLines;    
    float scrollOffset = 0;

    string logo = R"(
 _____   ___   _  __  _____ _          _ _
|__  /  / _ \ | |/ / / ____| |        | |
  / /  | | | || ' / | (___ | |__   ___| | |
 / /   | | | ||  <   \___ \| '_ \ / _ \ | |
/ /___ | |_| || . \  ____) | | | |  __/ | |
|_____(_)___/ |_|\_\|_____/|_| |_|\___|_|_|
)";
    istringstream logoStream(logo);
    string logoLine;

    while (getline(logoStream, logoLine))
    {
      
        replace(logoLine.begin(), logoLine.end(), '\t', ' ');
        outputLines.push_back(logoLine);
    }

    outputLines.push_back("");   //! this part is used for displaying the output on the shell

    while (!WindowShouldClose())
    {
        int key = GetCharPressed();
        while (key > 0)
        {
            if (key >= 32 && key <= 125)
                input += (char)key;

            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !input.empty())
            input.pop_back();

        if (IsKeyPressed(KEY_ENTER))
        {
            if (input == "quit")   //! the quit function
                break;

            outputLines.push_back("> " + input);

            bool matchedCommand = false;    //! for calculating the score

            ostringstream commandOutput;        //! this commandOutput function is used to pring the txt on the shell from sstream lib 
            streambuf* oldBuffer = cout.rdbuf(commandOutput.rdbuf());

        if (input.size()>=6 && input.substr(0,5)=="echo ")   //! the echo function is DONE
            { 
            
                Commands::echo(input.substr(5));
                matchedCommand = true;
                PlaySound(success);
            }

            if (input.substr(0,6)=="clear "||input.substr(0,5)=="clear")  //! clear function is DONE
            {
                
                Commands::clear();
                matchedCommand = true;
                PlaySound(success);
            }

            if (input.substr(0,3)=="pwd"||input.substr(0,4)=="pwd ") //! pwd command  is DONE
            {
                Commands::pwd();
                matchedCommand = true;
                PlaySound(success);
            }

            if (input.size() >= 6 && input.substr(0,6)=="mkdir ") //! makedirectory function is DONE
            {
                for (int i =0 ;i <input.size();i++){

                    if (input[i]=='r'&& isspace(input[i+1])){

                        int j = input.find('r')+1;

                        while (isspace(input[j])){j++;}

                        if(j==input.size()){commandOutput<<"not right "<<endl;

                        break;}

                        Commands::makeDirectory(input.substr(j));

                        matchedCommand = true;
                        
                        PlaySound(success);
                    }
                }
                 
            }

            if (input.substr(0, 3) == "cd ") //!change dirictory function is DONE
            {

                Commands::change(input);
                matchedCommand = true;
                PlaySound(success);
            }

            if (input.substr(0, 6) == "touch ")   //! touch function   is DONE 
            {
                Commands::createfile(input);
                matchedCommand = true;
                PlaySound(success);
            }

            if (input.substr(0, 2) == "ls"||input.substr(0,3)=="ls ")   //! ls function is DONE
            {
                Commands::list();
                matchedCommand = true;
                PlaySound(success);
            }

           if (input.substr(0, 3) == "dl ")     //! delete function 
{
    string filename = input.substr(3);

    if (fs::exists(filename))
    {
        if (fs::is_regular_file(filename) || fs::is_directory(filename))
        {
            Commands::del(input);
            matchedCommand = true;
            PlaySound(success);
        }
        else
        {
            matchedCommand = false;
        }
    }
    else
    {
        matchedCommand = false;
    }
}
            if (input.size() >= 5 && input.substr(0, 4) == "cat ") //! cat function is DONE
            {
                string filename = input.substr(4);
                if(!fs::exists(filename)){
                    matchedCommand= false;
                    }
                
                else if (fs::exists(filename)) {Commands::cat(input);
                                           matchedCommand = true;
                                         PlaySound(success);}
            }
 
            if (input.size() >= 4 && input.substr(0, 4) == "WOV ")      //! WOV function  is DONE
{
    size_t pos1 = input.find(" ", 4);
    if (pos1 == string::npos)
    {
        matchedCommand = false;
    }
    else
    {
        string filename = input.substr(4, pos1 - 4);
        if (fs::exists(filename) && fs::is_regular_file(filename))
        {
            Commands::WOV(input);
            matchedCommand = true;
            PlaySound(success);
        }
        else
        {
            matchedCommand = false;
        }
    }
}
           if (input == "help")
{
    commandOutput << "ZAKshell is a C++-based shell that provides basic commands "<<endl
                  << "to help you manage files, folders, and directories." << endl;
    commandOutput << "You can earn points by entering the correct commands. "<<endl
                  << "But be careful! Too many incorrect commands will cost you "<<endl
                  << "your lives, and losing all your lives will end the game!" << endl;

    commandOutput << "\nI HOPE YOU ENJOY IT!" << endl;
    commandOutput << "\n========== AVAILABLE COMMANDS ==========" << endl;
    commandOutput << "1. echo  -> Prints text on the shell." << endl;
    commandOutput << "2. pwd   -> Displays the current working directory." << endl;
    commandOutput << "3. cat   -> Displays the contents of a text file." << endl;
    commandOutput << "4. clear -> Clears the shell screen." << endl;
    commandOutput << "5. WOV   -> Overwrites a text file, replacing its old content." << endl;
    commandOutput << "6. dl    -> Deletes a file or folder, including non-empty folders." << endl;
    commandOutput << "7. ls    -> Lists the contents of the current directory." << endl;
    commandOutput << "8. mkdir -> Creates a new empty folder." << endl;
    commandOutput << "9. touch -> Creates a new empty file." << endl;
    commandOutput << "10. quit -> Closes ZAKshell." << endl;
    commandOutput << "11. cd   -> Changes the current working directory." << endl;
                    PlaySound(success);

    matchedCommand = true;
}

            cout.rdbuf(oldBuffer);

            if (matchedCommand)
            {
                score += 10;
                level = 1 + (score / 100);
                if (score%100==0){PlaySound(increase);}
            }
            
            else
            {
                lives--;
                commandOutput << "Unknown or invalid command. Lives left: " << lives << "\n";
               if (lives==4){PlaySound(lostlife);}
               if (lives == 3){PlaySound(incorrect);}
               if (lives ==2 ){PlaySound(Almostdie);}

            }

            string result = commandOutput.str();

            if (input.substr(0,6)=="clear "||input.substr(0,5)=="clear") 
            {
                outputLines.clear();
                scrollOffset = 0;
                matchedCommand = true;
            }

            istringstream outputStream(result);
            string line;

            while (getline(outputStream, line))
            {
                outputLines.push_back(line);
            }

            input.clear();

            
            if (lives <= 0)
            {
                break;
            }
        }

        BeginDrawing();

        ClearBackground(BLACK);

        DrawTexturePro(
            background,
            {0, 0, (float)background.width, (float)background.height},
            {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
            {0, 0},
            0.0f,
            WHITE
        );

   
        int bottomLabelY = 702;
        int bottomValueY = 724;

        // Badge 1 (Left)
        DrawText("SCORE", 140, bottomLabelY, 16, GOLD);
        DrawText(to_string(score).c_str(), 140, bottomValueY, 24, GOLD);

        // Badge 2 (Middle)
        DrawText("LIVES", 560, bottomLabelY, 16, RED);
        DrawText(to_string(lives).c_str(), 560, bottomValueY, 24, RED);

        // Badge 3 (Right)
        DrawText("LEVEL", 960, bottomLabelY, 16, SKYBLUE);
        DrawText(to_string(level).c_str(), 960, bottomValueY, 24, SKYBLUE);

        int startX = 30;
        int startY = 100;
        int lineHeight = 25;

        int promptY = startY + (int)outputLines.size() * lineHeight;
        int bottomLimit = GetScreenHeight() - 130;

        int inputY = promptY - (int)scrollOffset;
        if (inputY > bottomLimit - lineHeight)
        {
            scrollOffset += lineHeight;
        }
        scrollOffset = std::max(0.0f, scrollOffset);
        inputY = promptY - (int)scrollOffset;

        BeginScissorMode(
            startX,
            startY,
            GetScreenWidth() - startX - 20,
            bottomLimit - startY
        );

        float spacing = 1.0f;

        for (int i = 0; i < (int)outputLines.size(); i++)
        {
            int y = startY + i * lineHeight - (int)scrollOffset;

            DrawTextEx(
                monoFont,
                outputLines[i].c_str(),
                {(float)startX, (float)y},
                (float)fontSize,
                spacing,
                RAYWHITE
            );
        }

        string promptText = "> " + input;
        DrawTextEx(
            monoFont,
            promptText.c_str(),
            {(float)startX, (float)inputY},
            (float)fontSize,
            spacing,
            RAYWHITE
        );

        Vector2 promptSize = MeasureTextEx(monoFont, promptText.c_str(), (float)fontSize, spacing);
        DrawTextEx(
            monoFont,
            "_",
            {(float)startX + promptSize.x, (float)inputY},
            (float)fontSize,
            spacing,
            GREEN
        );

        EndScissorMode();

        EndDrawing();
    }

    if (monoFont.texture.id != GetFontDefault().texture.id)
    {
        UnloadFont(monoFont);
    }
    UnloadTexture(background);
    UnloadSound(welcomeSound);  //! sounds 
     CloseAudioDevice();
    CloseWindow();

    return 0;
}