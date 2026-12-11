#include <iostream>
#include <conio.h>

//for music
#include <windows.h>
#include <mmsystem.h>

using namespace std;
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

const int ROW = 12;
const int COL = 8;
const char keys[] = "asdfjkl;";
struct Tile {
    int row;
    int col;
    char ch;
    bool active;
    bool isGreen;
};

void instructions(){
    cout<<"\n";
    cout<<"--------------------------\n";
    cout<<"    HOME_TYPING_TILES     \n";
    cout<<"--------------------------\n";
    cout<<"HOW TO PLAY:\n";
    cout << "  1. Tiles with a letter fall down the screen.\n";
    cout << "  2. Press the matching key: a s d f j k l ;\n";
    cout << "  3. If a tile reaches the bottom, you lose a life.\n";
    cout << "  4. Press q to quit.\n\n";
    cout << "  Press ENTER to start...";
    cin.get();
    system("cls");
}
void drawKey(int screenRow, int col, char keyChar,bool isGreen) {
    int screenCol = (col * 6) + 3;
    if (!isGreen) {
        cout << "\033[" << screenRow << ";" << screenCol << "H"<< "\033[31m[" << keyChar << "]\033[0m" << flush;
    }
    else
        cout << "\033[" << screenRow << ";" << screenCol << "H"<< "\033[32m[" << keyChar << "]\033[0m" << flush;

}
void comboFunction(int &combo ) {
    if (combo >=10 && combo<20) {
        cout << "\033[" << (ROW + 8) << ";1H Combo x1" << flush;
    }
     else if (combo>= 20 && combo<30) {
         cout << "\033[" << (ROW + 8) << ";1H Combo x2" << flush;

     } else if (combo>= 30&& combo<40) {
         cout << "\033[" << (ROW + 8) << ";1H Combo x3" << flush;

     }
     else if (combo>= 40 && combo<50) {
         cout << "\033[" << (ROW + 8) << ";1H Combo x4" << flush;
     }
     else if (combo>= 50 && combo<60) {
         cout << "\033[" << (ROW + 8) << ";1H Combo x6" << flush;

     }
     else if (combo>= 60 && combo<66) {
         cout << "\033[" << (ROW + 8) << ";1H Near Perfect" << flush;

     }
     else if (combo==66) {
         cout << "\033[" << (ROW + 8) << ";1H Perfect" << flush;

     }
     else if (combo==0) {
         cout << "\033[" << (ROW + 8) << ";1H          " << flush;

     }


}
void erase(int screenRow, int col){
    int screenCol = (col * 6) + 3;
    cout << "\033[" << screenRow << ";" << screenCol << "H" << "   " << flush;
}
void grid(){
    for (int r = 0; r < ROW; r++) {
        cout << "|";
        for (int c = 0; c < COL; c++) {
            cout << "     ";
            cout << "|";
        }
        cout << "\n";
    }
    for (int i = 0; i < 8; i++) {
    cout << "  [" << keys[i] << "] ";}
}
void keyhandle(Tile tiles[], int maximum, int &score,int &combo){
    if (!_kbhit()) {
        return;
    }
    char userpress=getch();
    int lowest=-1;
    int saverow=-1;
    for (int i=0;i<maximum;i++){
        if (userpress==tiles[i].ch && tiles[i].active==true && tiles[i].row>lowest){
            lowest=tiles[i].row;
            saverow=i;
        }
    }
    if (saverow != -1 and tiles[saverow].ch == userpress) {
        erase(tiles[saverow].row, tiles[saverow].col);
        if (userpress==tiles[saverow].ch && tiles[saverow].isGreen==false) {
            score=score-1;
            combo=0;
            PlaySound(TEXT("wrong.wav"), NULL, SND_FILENAME | SND_ASYNC);
        }
        else {
            score += 1;
            combo =combo+1;
            PlaySound(TEXT("right.wav"), NULL, SND_FILENAME | SND_ASYNC);
        }
        tiles[saverow].active = false;
    }
}
void checkEndline(Tile tiles[], int maximum, int &lives) {
    for (int i = 0; i < maximum; i++) {
        if (tiles[i].active && tiles[i].row >= ROW && tiles[i].isGreen==true) {
            lives=lives-1;

        }
    }
}

void goldRush(int &score) {
    const int MAX = 20;
    Tile tiles[MAX];

    for (int i = 0; i < MAX; i++) {
        tiles[i].active = false;
    }
    const int SPAWN_TICKS = 20;// spawning stops after this many ticks
    int tick = 0;
    // keep running until spawning is over AND every tile has finished
    while (true) {
        if (tick < SPAWN_TICKS && tick % 1==0) {
            for (int i = 0; i < MAX; i++) { //btw this MAX is our total indexes of the tile array
                if (!tiles[i].active) {
                    tiles[i].row = 1;
                    tiles[i].col = rand() % COL;
                    tiles[i].ch = keys[tiles[i].col];
                    tiles[i].active = true;
                    //always green tiles
                    tiles[i].isGreen=true;
                    break;
                }
            }
        }

        //draw all active tiles
        for (int i = 0; i < MAX; i++)
            if (tiles[i].active)
                drawKey(tiles[i].row, tiles[i].col, tiles[i].ch,tiles[i].isGreen);

        //sleep happens for all drawn tilrs at one time

        this_thread::sleep_for(chrono::milliseconds(500));


        cout << "\033[" << (ROW + 2) << ";1HScore: " << score << "   " << flush;

        if (_kbhit()) {

        char userpress=getch();
        int lowest=-1;
        int saverow=-1;
        for (int i=0;i<MAX;i++){
            if (userpress==tiles[i].ch && tiles[i].active==true && tiles[i].row>lowest){
                lowest=tiles[i].row;
                saverow=i;
            }
        }

        if (saverow != -1 and tiles[saverow].ch == userpress) {
            erase(tiles[saverow].row, tiles[saverow].col);
            score += 1;
            PlaySound(TEXT("right.wav"), NULL, SND_FILENAME | SND_ASYNC);
            tiles[saverow].active = false;
        }
        }

        bool anyActive = false;
        for (int i = 0; i < MAX; i++) {
            if (tiles[i].active) {
                erase(tiles[i].row, tiles[i].col);
                tiles[i].row++;
                if (tiles[i].row > ROW) tiles[i].active = false;
                else anyActive = true;
            }
        }
        tick++;
        // stop when no more spawning and no tile is left
        if (tick >= SPAWN_TICKS && !anyActive) break;
    }
}

int main(){
    system("cls");
    instructions();
    // PlaySound(TEXT("mainTrackFinal.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    grid();
    int score=0;
    int lives =50;
    int combo =0;
    // acuuracy
    int  greenKeyPress=0;
    int redKeyPress=0;
    srand(time(0));
    int  probabiltyForGreenRedTiles;

    const int MAX = 20;
    Tile tiles[MAX];
    for (int i = 0; i < MAX; i++) {
        tiles[i].active = false;
    }
    const int SPAWN_TICKS = 170;// spawning stops after this many ticks
    int tick = 0;
    // keep running until spawning is over AND every tile has finished


    // varibles for game speed
    int tickGapForMod = 0;
    int sleepBwDrawAndErase = 0;

    // // CLOCK
    // int clock = 0;

    while (true) {
        if (tick <= 40) {
            cout << "\033[" << (5) << ";100H LEVEL ONE "  << flush;
            tickGapForMod = 4;
            sleepBwDrawAndErase = 500;

        }else if (tick >40 && tick <= 90){
            cout << "\033[" << (5) << ";100H LEVEL TWO"  << flush;

            tickGapForMod = 3;
            sleepBwDrawAndErase = 400;
        }else {
            cout << "\033[" << (5) << ";100H LEVEL THREE "  << flush;

            tickGapForMod = 2;
            sleepBwDrawAndErase = 250;
        }

        //spawn one tile every 4 ticks 
        if (tick < SPAWN_TICKS && tick % tickGapForMod == 0) {
            for (int i = 0; i < MAX; i++) { //btw this MAX is our total indexes of the tile array
                if (!tiles[i].active) {
                    tiles[i].row = 1;
                    tiles[i].col = rand() % COL;
                    tiles[i].ch = keys[tiles[i].col];
                    tiles[i].active = true;
                    //probability theory happening
                    probabiltyForGreenRedTiles=rand()%10;
                    if (probabiltyForGreenRedTiles >=0 && probabiltyForGreenRedTiles<=7) {
                        tiles[i].isGreen=true;
                    }
                    else
                        tiles[i].isGreen=false;

                    break;
                }
            }
        }
        //draw all active tiles
        for (int i = 0; i < MAX; i++)
            if (tiles[i].active)
                drawKey(tiles[i].row, tiles[i].col, tiles[i].ch,tiles[i].isGreen);

        //sleep happens for all drawn tilrs at one time

        cout << "\033[" << (ROW + 2) << ";1HScore: " << score << "   " << flush;
        cout << "\033[" << (ROW + 4) << ";1HLives: " << lives << "   " << flush;
        if (lives ==0) {
            cout << "\033[" << (ROW + 6) << ";1HGame Over : You Loose " << flush;
            return 0;
        }
        keyhandle(tiles, MAX, score,combo);
        comboFunction(combo);

        checkEndline(tiles, MAX, lives);

        this_thread::sleep_for(chrono::milliseconds(sleepBwDrawAndErase));
        //erase all
        bool anyActive = false;
        for (int i = 0; i < MAX; i++) {
            if (tiles[i].active) {
                erase(tiles[i].row, tiles[i].col);
                tiles[i].row++;
                if (tiles[i].row > ROW) tiles[i].active = false;
                else anyActive = true;
            }
        }
        tick++;
        // stop when no more spawning and no tile is left
        if (tick >= SPAWN_TICKS && !anyActive) break;
    }
    // move cursor below the grid
    cout << "\033[" << (8) << ";100H GOLD RUSH "  << flush;

    goldRush(score);


    cout << "\033[" << (ROW + 1) << ";1H"<<endl;
    cout<< "Your Final Score:"<<score<<endl;   
    // PlaySound(NULL, 0, 0);

}