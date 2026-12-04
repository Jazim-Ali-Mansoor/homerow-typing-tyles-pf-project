#include <iostream>
#include <conio.h>
using namespace std;
#include <cstdlib>
#include<chrono>
#include<thread>
const int ROW=12;
const int COL=8;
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
//Plus 1 Draw Erase
void drawKey(int screenRow,int col, char keyChar) {
    int screenCol = (col * 6) + 3; // calculate x-coord inside the chosen column
    cout << "\033[" << screenRow << ";" << screenCol << "H"  << "[" << keyChar << "]" << flush; //move cursor to (screenRow, screenCol) and print the tile
}
void erase(int screenRow, int col){
    int screenCol = (col * 6) + 3;
    cout <<"\033[" <<screenRow<<";"<< screenCol <<"H" << "   " << flush;   
}
void grid(){
    for (int r = 0; r < ROW; r++) {
        cout << "|";
        for (int c = 0; c < COL; c++) {
            cout << "     ";
            cout<<"|";
        }
        cout << "\n";
    }
}
int main(){
    system("cls");
    instructions();
    grid();
    for(int i = 1; i<=ROW; i++){
        drawKey(i,3,'X');
        drawKey(i,0,'S');
<<<<<<< HEAD

=======
>>>>>>> 1cbdf4c63db8d0c4cf968c926a9973ad395958b3
        this_thread::sleep_for(chrono::milliseconds(500));
        erase(i,0);
        erase(i,3);
    } 
    //move our cursor safely below the grid when finished!
    cout << "\033[" << (ROW + 1) << ";1H";
}