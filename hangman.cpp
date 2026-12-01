#include<iostream>
#include<fstream>
#include<Windows.h>
#include<ctime>
using namespace std;
void hangman_head() {
    cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"       |"<<endl ;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl; 
    cout<<endl;     
}
void hangman_body() {
     cout<<"    +---+"<<endl;
    cout<<"    |   |"<<endl;
    cout<<"    O   |"<<endl;
    cout<<"    |   |" <<endl;
    cout<<"        |"<<endl;
    cout<<"        |"<<endl;
    cout<<" --------- "<<endl; 
    cout<<" --------- "<<endl; 
    cout<<endl;     
}
void hangman_right_hand() {
     cout<<"    +---+"<<endl;
    cout<<"    |   |"<<endl;
    cout<<"    O   |"<<endl;
    cout<<"    |\\  |" <<endl;
    cout<<"        |"<<endl;
    cout<<"        |"<<endl;
    cout<<" --------- "<<endl; 
    cout<<" --------- "<<endl;      
    cout<<endl;
}
void hangman_left_hand() {
 cout<<"   +---+ "<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"  /|\\  |" <<endl;
    cout<<"   |   |"<<endl;
    cout<<"       |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl;
    cout<<endl;      
}
void hangman_right_leg() {
 cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"  /|\\  |" <<endl;
    cout<<"   |   |"<<endl;
    cout<<"    \\  |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl; 
    cout<<endl;     
}
void hangman_left_leg() {
 cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"  /|\\  |" <<endl;
    cout<<"   |   |"<<endl;
    cout<<"  / \\  |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl; 
    cout<<endl;     
}


int main() {
   
}