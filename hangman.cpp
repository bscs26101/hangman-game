#include<iostream>
#include<fstream>
#include<Windows.h>
#include<ctime>
#include<string>
using namespace std;
void random_cat(int c) {
    if (c==1) {
            cout<<"Food catagory has been selected randomly!";
            return;
        }
    else if (c==2) {
            cout<<"Animal catagory has been selected randomly!";
            return;
        }
    else if (c==3) {
            cout<<"Transportation catagory has been selected randomly!";
            return;
        }
    else if (c==4) {
            cout<<"colors catagory has been selected randomly!";
            return;
        }
    else if (c==5) {
            cout<<"Plants catagory has been selected randomly!";
            return;
        }
}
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
    int catagory;
    srand(0);
    int choice;
    Sleep(400);
    cout<<"\n===========================HANGMAN===========================\n";
    Sleep(400);
    hangman_left_leg();
    Sleep(400);
   cout<<"=============================MENU=============================\n";
   Sleep(500);
   cout<<"1. Play game with random catagory\n";
   Sleep(500);
   cout<<"2. Choose a catagory and play\n";
   Sleep(500);
   while(true){
   cout<<"Enter Your Choice = ";
   if(!choice) {
            cout<<"Please Enter a valid number!\n";
            continue;
        }
   if (choice<1||choice>2)
   {
    cout<<"Invalid Input!\n";
    continue;
   }
    else break;}
   switch (choice)
   {
   case 1:
    catagory=(rand()%5)+1;
    random_cat(catagory);
    break;
   
   case 2:{
    cout<<"===========================Catagories===========================\n";
    Sleep(500);
    cout<<"1. Food\n";
    Sleep(500);
    cout<<"2. Animals\n";
    Sleep(500);
    cout<<"3. Transportation\n";
    Sleep(500);
    cout<<"4. Color\n";
    Sleep(500);
    cout<<"5. Plants\n";
    Sleep(500);
    while(true) {
        cout<<"Enter The catagory number you want to play = ";
        if(!catagory) {
            cout<<"Please Enter a valid number!\n";
            continue;
        }
        if (catagory<1||catagory>5) {
            Sleep(200);
            cout<<"Invalid Input!\n";
            continue;
        }
    }
    read_catagory(catagory);
    break;
   }
    
}
   
}