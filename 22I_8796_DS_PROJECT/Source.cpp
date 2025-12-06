//M.USMAN GHANI
//22I-8796
//SE-F
//DS-PROJECT
#include<iostream>
#include<sstream>
#include<string>
#include<fstream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <climits>
#include <conio.h>
#include<vector>
//#include <SFML/Audio.hpp>
#include"Header.h"
using namespace std;
int main()
{
        //For Bg Music

  /*  sf::Music backgroundMusic;

    if (!backgroundMusic.openFromFile("Bg_music.mp3")) {
        return EXIT_FAILURE;
    }*/

    //backgroundMusic.setVolume(50);

    //backgroundMusic.setLoop(true);


    //backgroundMusic.play();

    ////Car Effect
    //sf::Music CAR_SOUND;

    /*if (!CAR_SOUND.openFromFile("Car_Music.mp3")) {
        return EXIT_FAILURE;
    }

    CAR_SOUND.setVolume(50);

    CAR_SOUND.setLoop(true);


    backgroundMusic.play();*/

    //Game Loop
    int numVertices = 10; // Example: 10 nodes representing the game map
    Game raceCarMap= SetMap(numVertices);
    PrintSpeedOdyssey();

    while (true)
    {
        
        system("cls");
menu:
        cout << "\n===== "; printColorText("Speedway Odyssey Menu", bright_green);cout<< " ===== \n" << endl;
    cout << "\n1. Start Manual Mode" << endl;
    cout << "\n2. Start Automatic Mode" << endl;
    cout << "\n3. Start Timer Mode" << endl;
    cout << "\n4. Start Guess(Minesweeper) Mode" << endl;
    cout << "\n5. Controls/Instructions" << endl;
    cout << "\n6. High Scores/Leaderboard" << endl;
    cout << "\n7. Exit Game" << endl;
    cout << "\n==============================" << endl;
    cout << "\nEnter your choice: \n";

    int choice,a,b;
    Verify(choice);

    // Process user choice
    switch (choice) {
    case 1:
       // backgroundMusic.stop();
        system("cls");
        cout << "Select Difficulty\n\n1.Easy\n2.Medium\n3.Hard\n4.Extreme\n";
        Verify(choice);
        system("cls");
        switch (choice)
        {
        case 1:
            //Easy
            
            system("cls");
          //  CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('E', raceCarMap);
            Manual_Mode(raceCarMap);
          //  CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;
            break;
        case 2:
            //Medium
            system("cls");
          //  CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('M', raceCarMap);
            Manual_Mode(raceCarMap);
           // CAR_SOUND.stop();
           // backgroundMusic.play();
            goto menu;
            break;
        case 3:
            //Hard
            system("cls");
          //  CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('H', raceCarMap);
            Manual_Mode(raceCarMap);
           // CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;
            break;
        case 4:
            //Extreme
            system("cls");
          //  CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('V', raceCarMap);
            Manual_Mode(raceCarMap);
          //  CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;
            break;
        
        default:
            cout << "\nInvalid Choice-Press Any Key to Continue\n";
            _getch();
         //   backgroundMusic.play();
            break;
        }
            break;

    case 2:

      //  backgroundMusic.stop();
        system("cls");
     //   CAR_SOUND.play();
        Clear(raceCarMap);
        Automatic_BFS(raceCarMap);
        cout << "\nAutomatic Mode Complete!!!\n\n";
        cout << "Press Any Key to Continue\n";
        _getch();
        system("cls");
      //  CAR_SOUND.stop();
       // backgroundMusic.play();
        goto menu;
        break;
    case 3:

     //   backgroundMusic.stop();
        system("cls");
        cout << "Select Time Duration\n\n1.One Minutes\n2.Two Minutes\n3.Three Minutes\n4.Four Minutes\n";
        Verify(choice);
        switch (choice)
        {
        case 1:
            //1-Min
            system("cls");
         //   CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('V', raceCarMap);
            Time_Mode(raceCarMap,60);
            system("cls");
            cout << "\n\nGame Ended!!! Press Any Key to Continue\n\n";
            _getch();
            system("cls");
          //  CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;

            break;
        case 2:
            //2-Min
            system("cls");
          //  CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('V', raceCarMap);
            Time_Mode(raceCarMap,120);
            system("cls");
            cout << "\n\nGame Ended!!! Press Any Key to Continue\n\n";
            _getch();
            system("cls");
          //  CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;

        case 3:
            //3-Min
            system("cls");
          //  CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('V', raceCarMap);
            Time_Mode(raceCarMap, 180);
            system("cls");
            cout << "\n\nGame Ended!!! Press Any Key to Continue\n\n";
            _getch();
            system("cls");
         //   CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;

        case 4:
            //4-Min
            system("cls");
         //   CAR_SOUND.play();
            Clear(raceCarMap);
            raceCarMap.GenerateObstaclesWithQueue('V', raceCarMap);
            Time_Mode(raceCarMap, 240);
            system("cls");
            cout << "\n\nGame Ended!!! Press Any Key to Continue\n\n";
            _getch();
            system("cls");
          //  CAR_SOUND.stop();
          //  backgroundMusic.play();
            goto menu;


        default:
            cout << "\nInvalid Choice-Press Any Key to Continue\n";
            _getch();
         //   backgroundMusic.play();
            system("cls");
            goto menu;
            break;
        }

        break;
    case 4:

     //   backgroundMusic.stop();
     //   CAR_SOUND.play();
        
        system("cls");
        Clear(raceCarMap);
        raceCarMap.GenerateObstaclesWithQueue('V', raceCarMap);
        Guess_Mode(raceCarMap);
     //   CAR_SOUND.stop();
     //   backgroundMusic.play();
        goto menu;
        break;

    case 5:
        system("cls");
        cout << "\nCONTROLS\n\n";
        cout << "(Move Up)          : W,arrowUp\n";
        cout << "(Move Down)        : S,arrowDown\n";
        cout << "(Move Left)        : A,arrowLeft\n";
        cout << "(Move Right)       : D,arrowRight\n";
        cout << "(Back to Main Menu): ESC\n\n\n";
        cout << "OBSTACLES\n\n";
        printColorText("T(Trap)", red);
        cout << "   : -50 Health\n";
        printColorText("H(Hazard)", orange);
        cout << " : -30 Health\n";
        printColorText("P(PotHole)", yellow);
        cout << ": -10 Health\n\n\n";
        cout << "BONUSES\n\n";
        printColorText("B(Regular Bonus)", green);
        cout << ": +10 Points\n";
        printColorText("J(JackPot)", blue);
        cout << "      : +100 Points\n";
        printColorText("2(x2 Score Multiplier)", cyan);
        cout << "\n";
        printColorText("3(x3 Score Multiplier)", magenta);
        cout << "\n\n\n";
        cout << "GAME MODES\n\n";
        cout << "MANUAL      : (Easy,Medium,Hard,Extreme)\n";
        cout << "AUTOMATIC   : (BFS algorithm)\n";
        cout << "TIMER       : (1-4 Minutes)\n";
        cout << "MINESWEEPER : (Guess Traps and Bonuses)\n\n\n";
        cout << "Press Any Key to Continue\n\n";
        _getch();
        system("cls");
        goto menu;
        break;
    case 6:
        system("cls");
        getScore();
        cout << "\n\nPress Any Key to Continue\n\n";
        _getch();
        system("cls");


        goto menu;
        break;

    case 7:
        cout << "Exiting the game. Goodbye!" << endl;
        exit(0);
        break;
    default:
        cout << "\nInvalid Choice-Press Any Key to Continue\n";
        _getch();
        break;
    }

    
    }




















	return 0;
}