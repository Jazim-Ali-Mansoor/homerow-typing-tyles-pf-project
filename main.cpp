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
void drawKey(int screenRow, int col, char keyChar) {
    int screenCol = (col * 6) + 3;
    cout << "\033[" << screenRow << ";" << screenCol << "H" << "[" << keyChar << "]" << flush;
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
void keyhandle(Tile tiles[], int maximum, int &score){
    if (!_kbhit()) {
        return;
    }
    char userpress=getch();
    int lowest=-1;
    int saverow=-1;
    for (int i=0;i<maximum;i++){
        if (userpress==tiles[i].ch and tiles[i].active==true and tiles[i].row>lowest){
            lowest=tiles[i].row;
            saverow=i;
        }
    }
    if (saverow != -1 and tiles[saverow].ch == userpress) {
        erase(tiles[saverow].row, tiles[saverow].col);
        tiles[saverow].active = false;
        score += 1;
       cout << "\033[" << (ROW + 2) << ";1HScore: " << score << "   " << flush;
    }
}
int main(){
    system("cls");
    instructions();
    // PlaySound(TEXT("mainTrack.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
    grid();
    int score=0;
    srand(time(0));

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
            tickGapForMod = 4;
            sleepBwDrawAndErase = 500;
        }else if (tick >40 && tick <= 90){
            tickGapForMod = 3;
            sleepBwDrawAndErase = 400;
        }else {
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
                    break;
                }
            }
        }
        //draw all active tiles
        for (int i = 0; i < MAX; i++)
            if (tiles[i].active)
                drawKey(tiles[i].row, tiles[i].col, tiles[i].ch);

        //sleep happens for all drawn tilrs at one time
        keyhandle(tiles, MAX, score);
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
    cout << "\033[" << (ROW + 1) << ";1H"<<endl;
    cout<< "Your Final Score:"<<score<<endl;   
    PlaySound(NULL, 0, 0);
}