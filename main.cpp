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

void keyDropDown(){
    cout << "\033[1;1H";
    for (int i = 0; i < ROW ; i++) {
       cout << "| [X]" << flush;
       this_thread::sleep_for(chrono::milliseconds(500));
       cout << "\b\b\b" << "   " << flush;
       cout << '\n';
    }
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
    keyDropDown();
}
