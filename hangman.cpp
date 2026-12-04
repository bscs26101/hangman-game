#include <iostream>
#include <fstream>
#include <Windows.h>
#define WIN32_LEAN_AND_MEAN
#include <ctime>
#include <cstring>
#include <string>
#include <cstdlib>
using namespace std;
string read_arr[100];
int word_count=0;
bool readInt(int* value);
void hangman_nothing() {
    cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"--------- "<<endl;
    cout<<"--------- "<<endl;
    cout<<endl;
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
void PrintHangman(int wrong) {
    if (wrong==0)
    {
       hangman_nothing();
    }
    if (wrong==1)
    {
       hangman_head();
    }
    if (wrong==2)
    {
       hangman_body();
    }
    if (wrong==3)
    {
       hangman_right_hand();
    }
    if (wrong==4)
    {
       hangman_left_hand();
    }
    if (wrong==5)
    {
       hangman_right_leg();
    }
    if (wrong==6)
    {
       hangman_left_leg();
    }
}
void check_Win_Lose(int guess,int count) {
    if (guess==count) {
        cout<<"You Won!!!";
        Sleep(200);
        return;
    }
    else {
        cout<<"You Lose!!!";
        Sleep(200);
        return;
    }
}
void show_underscores(int count,char index[]) {
    cout<<" ";
    for (int i = 0; i < count; i++)
    {
       if (index[i]!='\0')
            cout<<index[i]<<" ";
        else
            cout<<"_ ";
    }
    cout<<endl;
}
void letter_guess() {
        int choice1,total=0;
    while(true){
        cout<<"1.Enter whole word \n";
        Sleep(400);
        cout<<"2. Guess letter by letter\n";
        Sleep(400);
        if(!readInt(&choice1)||choice1<1||choice1>2){
            cout<<"Invalid choice\n";
            continue;
        }
        break;
    }
    int wrong=0,correct=0;
    char wword[15];
    char index1[15] {};
    int alpha_count=0;
    char word[15];
    char repeat[32]={};
    char alpha;int j=0;
        // for (int i = 0; word[i]!='\0' ; i++) {
        //     alpha_count++;
        // }
    int index = rand() % word_count;
    strcpy(word, read_arr[index].c_str());
    alpha_count = strlen(word);
    if(choice1==1) {
        show_underscores(alpha_count,index1);
        cout<<"Enter word "<<endl;
        cin>>wword;
        for(int i = 0;i<alpha_count;i++) {
            if(wword[i]>='a'&&wword[i]<='z'){
                wword[i]-=32;
            }
            if(wword[i]==word[i]){
                total++;
            }
        }
        if(total==alpha_count) {
            cout<<"Whole word is guessed!"<<endl;
            return;
        }
        else {
            cout<<"Incorrect guess";
            wrong+=2;
            if (wrong==6) {
            cout<<"You Lose!!\n";
            cout<<word;
            Sleep(200);
            return;
        }    
        }
    } 
    else{
    while (true) {
        bool correct_guess=false;
        show_underscores(alpha_count,index1);
        aksam:
        cout<<"Enter an alphabet to guess = ";
        cin>>alpha;
        if (!((alpha>='A'&& alpha<='Z')||(alpha>='a'&& alpha<='z'))) {
            cout<<"Enter a letter\n";
                continue;
        }
        if (alpha>='a'&&alpha<='z') {
            alpha-=32;
        }
        for (int i = 0;i<j;i++) {
            if (alpha==repeat[i]) {
                cout<<"Repeated letter was entered\n";
                goto aksam;
            }
        }
        repeat[j]=alpha;
        j++;
        for (int i = 0; i < alpha_count; i++) {
            if (alpha==word[i]) {
                index1[i]=alpha;
                correct_guess=true;
            }   
        }
        if (correct_guess) {
            cout<<"Correct Guess!!\n";
            Sleep(100);
            correct++;
        }
        else {
        cout<<"Wrong Guess!!\n";
        Sleep(100);
        wrong++;
        }
        PrintHangman(wrong);
        if (correct==alpha_count) {
            cout<<"You Won";
            Sleep(200);
            break;
        }
        if (wrong==6) {
            cout<<"You Lose!!\n";
            cout<<word;
            Sleep(200);
            break;
        }    
    }
}
}
bool readInt(int* value) {
    if (!(cin >> *value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return true;
}
void random_cat(int c) {
    if (c==1) {
            cout<<"Food catagory has been selected randomly!\n";
            return;
        }
    else if (c==2) {
            cout<<"Animal catagory has been selected randomly!\n";
            return;
        }
    else if (c==3) {
            cout<<"Transportation catagory has been selected randomly!\n";
            return;
        }
    else if (c==4) {
            cout<<"colors catagory has been selected randomly!\n";
            return;
        }
    else if (c==5) {
            cout<<"Plants catagory has been selected randomly!\n";
            return;
        }
}
void read_catagory(int c) {
    string word;
    int count=0;
    ifstream read;
    if (c==1) {
            read.open("catagory_food.txt");
        }
    else if (c==2) {
            read.open("catagory_animal.txt");
        }
    else if (c==3) {
            read.open("catagory_tran.txt");
        }
    else if (c==4) {
            read.open("catagory_color.txt");
        }
    else if (c==5) {
            read.open("catagory_plants.txt");
        }
    if (!read)
        {
            cout<<"Cannot open catagory file! ";
            return;
        }
    while(getline(read,word)&&count<100) {
        if (!word.empty() && word[word.length() - 1] == '\r') {
            word.erase(word.length() - 1);
        }   
        if (word.empty()) {
            continue;
        }
        bool isWord = true;
        for (int i = 0; i < (int)word.length(); i++) {
           char ch = word[i];
        //    if (!(ch>='A'&&ch<='Z')||(ch>='a'&&ch<='z')) {
        //         isWord = false;
        //         break;
        //     }
            if (word[i] >= 'a' && word[i] <= 'z') {
                word[i] -= 32;
            }
        }
        if (!isWord) {
            cout<<"Invalid Line skipped \n";
            continue;
        }
        read_arr[count]=word;
        count++;
    }
    // This loop is to check if reading is successful 
    // for (int i = 0; i < count; i++) {
    //     cout<<read_arr[i]<<" ";
    // }
    word_count=count;
    read.close();
}
int main() {
    int catagory;
    srand(time(0));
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
//    if(!choice) {
//             cout<<"Please Enter a valid number!\n";
//             continue;
//         }
   if (!readInt(&choice) || choice < 1 || choice > 2) {
    cout<<"Invalid Input!\n";
    continue;
   }
    else break;}
   switch (choice)
   {
   case 1:
    catagory=(rand()%5)+1;
    random_cat(catagory);
    read_catagory(catagory);
    if (word_count==0) {
        cout<<"No words found!\n";
        break;
    }
    letter_guess();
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
            if (!readInt(&catagory)||catagory<1||catagory>5) {
                cout<<"Invalid Input!\n";
                Sleep(200);
                continue;
            }
            break;
        }
    read_catagory(catagory);
    if (word_count==0) {
        cout<<"No words found!\n";
        break;
    }
    letter_guess();
    break;
    }
   }  
}
