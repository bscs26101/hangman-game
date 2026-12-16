#include <iostream>
#include <fstream>
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <ctime>
#include <string>
#include <cstdlib>
#include<cctype>
#include<conio.h>
#define BLACK        0
#define BLUE         1
#define GREEN        2
#define CYAN         3
#define RED          4
#define MAGENTA      5
#define BROWN        6
#define LIGHTGRAY    7
#define DARKGRAY     8
#define LIGHTBLUE    9
#define LIGHTGREEN   10
#define LIGHTCYAN    11
#define LIGHTRED     12
#define LIGHTMAGENTA 13
#define YELLOW       14
#define WHITE        15
using namespace std;
string read_arr[100];
int played=0;
int win=0;
int streak=0;
int word_count=0;
int score[10] {};
bool hintGame(string &show,string word, int length){
    int a = 0;
    int num;
    int index[8]={};
     for(int i=0;i<length;i++){
          if(show[i]=='_'){
             index[a]=i;
             a++;
          }
     }
     if(a==1){
       // cout<<"No hint at this moment!!"<<endl;
        return false;
     }
     else{
        num = index[rand()%a];
        show[num]=word[num];
        return true;
     } 
}
void SetClr(int tcl, int bcl)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (tcl + (bcl * 16)));
}
void saveGame() {
    ofstream write("saveFile.txt");
    write<<played<<endl;
    write<<win<<endl;
    write<<streak<<endl;
    for (int i = 0; i < 5; i++)
    {
        write<<score[i]<<endl;
    }
}
void ShowStats() {
    ifstream read("saveFile.txt");
    if (!read)
    {
        cout<<"\nPlay at least one game before checking the scores!\n";
        Sleep(300);
        return;
    }
    read>>played;
    read>>win;
    read>>streak;
    for (int i = 0; i < win; i++)
    {
        read>>score[i];   
    }
    system("cls");
    cout<<"\n===========================STATS===========================\n";
    cout<<"Games Played : "<<played<<endl;
    cout<<"Games Won : "<<win<<endl;
    cout<<"Best Streak : "<<streak<<endl;
    cout<<"===========================Score Board===========================\n";
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (score[j]<score[j+1]) {
                swap(score[j],score[j+1]);
            }
        }
    }
    for (int i = 0; i < win; i++) {   
       cout<<score[i]<<endl; 
    }
}
bool readInt(int* value);
void hangman_nothing() {
    SetClr(2,8);
    cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"--------- "<<endl;
    cout<<"--------- "<<endl;
    cout<<endl;
    SetClr(15,8);
}
void hangman_head() {
    SetClr(14,8);
    cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"       |"<<endl ;
    cout<<"       |"<<endl;
    cout<<"       |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl; 
    cout<<endl;
    SetClr(15,8);     
}
void hangman_body() {
    SetClr(14,8);
    cout<<"    +---+"<<endl;
    cout<<"    |   |"<<endl;
    cout<<"    O   |"<<endl;
    cout<<"    |   |" <<endl;
    cout<<"        |"<<endl;
    cout<<"        |"<<endl;
    cout<<" --------- "<<endl; 
    cout<<" --------- "<<endl; 
    cout<<endl;
    SetClr(15,8);
}
void hangman_right_hand() {
    SetClr(14,8);
    cout<<"    +---+"<<endl;
    cout<<"    |   |"<<endl;
    cout<<"    O   |"<<endl;
    cout<<"    |\\  |" <<endl;
    cout<<"        |"<<endl;
    cout<<"        |"<<endl;
    cout<<" --------- "<<endl; 
    cout<<" --------- "<<endl;      
    cout<<endl;
    SetClr(15,8);
}
void hangman_left_hand() {
    SetClr(14,8);
    cout<<"   +---+ "<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"  /|\\  |" <<endl;
    cout<<"   |   |"<<endl;
    cout<<"       |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl;
    cout<<endl;
    SetClr(15,8);      
}
void hangman_right_leg() {
    SetClr(4,8);
    cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"  /|\\  |" <<endl;
    cout<<"   |   |"<<endl;
    cout<<"    \\  |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl; 
    cout<<endl;   
    SetClr(15,8);  
}
void hangman_left_leg() {
    SetClr(4,8);
    cout<<"   +---+"<<endl;
    cout<<"   |   |"<<endl;
    cout<<"   O   |"<<endl;
    cout<<"  /|\\  |" <<endl;
    cout<<"   |   |"<<endl;
    cout<<"  / \\  |"<<endl;
    cout<<"--------- "<<endl; 
    cout<<"--------- "<<endl; 
    cout<<endl;  
    SetClr(15,8);
}
void hangman_complete() {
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
string SecretWord() {
     string word {};
     while(1) {
     cout<<"\nEnter Secret Word (Hide from your friend):";
    while (true) {
        char ch = getch();
        if (ch == '\r') {
            break;
        }
        if (ch==0||ch==224) {
            getch();
            continue;
        }
        if (ch == 8) {
            if (!word.empty()) {
                word.pop_back();
                cout << "\b \b";
            }
            continue;
        }
        word += ch;
        cout << "*";
    }
    if (!word.empty())
        break;
    cout<<"\nWord must contain at least one character!\n";    
    }
    return word;
}
void SecretWordGuess(string raw) {
    string word = "";
    for (int i = 0; i < (int)raw.length(); i++)
        if (isalpha((unsigned char)raw[i]))
            word += (char)toupper((unsigned char)raw[i]);
    int n = word.length();
    string shown(n, '_');
    string used = "", wrongLetters = "";
    int wrong = 0;
    int choice;
    while (true) {
        cout << "\n1. Guess letter by letter\n2. Guess whole word\n";
        if (!readInt(&choice) || choice < 1 || choice > 2) {
            cout << "Invalid choice\n";
            continue;
        }
        break;
    }
    PrintHangman(0);
    while (true) {
        cout << " ";
        for (int i = 0; i < n; i++) cout << shown[i] << " ";
        cout << endl;
        cout << "Wrong letters: " << wrongLetters << endl;
        if (choice == 1) {
            cout << "Enter ONE letter = ";
            secret:
            string s;
            cin >> s;
             if(s=="?") {
                 if(wrong>=5){
                    cout<<"No hint after 5 wrong!!!"<<endl;
                    goto secret;
                }
                if(hintGame(shown,word,n)){
                    wrong++;
                    PrintHangman(wrong);
                    continue;
                }
                else{
                 cout<<"No hint at this moment"<<endl;
                 goto secret;
                }
            }
            if (s.length() != 1 || !isalpha((unsigned char)s[0])) {
                cout << "Enter exactly one letter!\n";
                continue;
            }
            char ch = (char)toupper((unsigned char)s[0]);
            if (used.find(ch) != string::npos) {
                cout << "Repeated letter!\n";
                continue;
            }
            used += ch;
            bool hit = false;
            for (int i = 0; i < n; i++)
                if (word[i] == ch) { 
                    shown[i] = ch; hit = true; 
                }
            if (hit){
                SetClr(10,8);
                 cout << "Correct Guess!!\n";
                 SetClr(15,8);}
            else {
                SetClr(4,8);
                cout << "Wrong Guess!!\n";
                SetClr(15,8);
                wrong++;
                wrongLetters += ch;
                wrongLetters += ' ';
            }
        }
        else {
            cout << "Enter whole word = ";
            string s;
            cin >> s;
            for (int i = 0; i < (int)s.length(); i++)
                s[i] = (char)toupper((unsigned char)s[i]);
            if (s == word) shown = word;
            else {
                cout << "Incorrect word! (-2)\n";
                wrong += 2;
                if (wrong > 6) wrong = 6;
            }
        }
        PrintHangman(wrong);
        if (shown == word) {
            SetClr(10,8);
            cout << "You Won!!!\n";
            score[win]=(10*n)+(20*(6-wrong));
            SetClr(15,8);
            played++;
            streak++;
            win++;
            break; 
        }
        if (wrong >= 6) { 
            SetClr(4,8);
            cout << "You Lose!!! Word was: " << word << endl;
            SetClr(15,8);
            streak=0; 
            played++;
            break; 
        }
    }
    saveGame();
    return;
}
void letter_guess() {
    string raw = read_arr[rand() % word_count];
    string word = "";
    for (int i = 0; i < (int)raw.length(); i++)
        if (isalpha((unsigned char)raw[i]))
            word += (char)toupper((unsigned char)raw[i]);
    int n = word.length();
    string shown = "";
    for (int i = 0; i < n; i++) {
    shown += '_';
    }
    string used , wrongLetters;
    int wrong = 0;
    int choice;
    while (true) {
        cout << "1. Guess letter by letter\n2. Guess whole word\n";
        if (!readInt(&choice) || choice < 1 || choice > 2) {
            cout << "Invalid choice\n";
            continue;
        }
        break;
    }
    PrintHangman(0);
    while (true) {
        cout << " ";
        for (int i = 0; i < n; i++) cout << shown[i] << " ";
        cout << endl;
        cout << "Wrong letters: " << wrongLetters << endl;
        if (choice == 1) {
            abc:
            cout << "Enter ONE letter = ";
            string s;
            cin >> s;
             if(s=="?") {
                 if(wrong>=5){
                    cout<<"No hint after 5 wrong!!!"<<endl;
                    goto abc;
                }
                if(hintGame(shown,word,n)){
                    wrong++;
                    PrintHangman(wrong);
                    continue;
                }
                else{
                 cout<<"No hint at this moment"<<endl;
                 goto abc;
                }
            }
            if (s.length() != 1 || !isalpha((unsigned char)s[0])) {
                cout << "Enter exactly one letter!\n";
                continue;
            }
            char ch = (char)toupper((unsigned char)s[0]);
            if (used.find(ch) != string::npos) {
                cout << "Repeated letter!\n";
                continue;
            }
            used += ch;
            bool hit = false;
            for (int i = 0; i < n; i++)
                if (word[i] == ch) { 
                    shown[i] = ch; 
                    hit = true;
                }
            if (hit){ 
                   SetClr(10,8);
                cout << "Correct Guess!!\n";
                   SetClr(15,8);}
            else {
                   SetClr(4,8);
                cout << "Wrong Guess!!\n";
                   SetClr(15,8);
                wrong++;
                wrongLetters += ch;
                wrongLetters += ' ';
            }
        }
        else {
            cout << "Enter whole word = ";
            string s;
            cin >> s;
            for (int i = 0; i < (int)s.length(); i++)
                s[i] = (char)toupper((unsigned char)s[i]);
            if (s == word) shown = word;
            else {
                   SetClr(4,8);
                cout << "Incorrect word! (-2)\n";
                   SetClr(15,8);
                wrong += 2;
                if (wrong > 6) wrong = 6;
            }
        }
        PrintHangman(wrong);
        if (shown == word) { 
               SetClr(10,8);
            cout << "You Won!!!\n";
               SetClr(15,8);
            score[win]=(10*n)+(20*(6-wrong));
            played++;
            win++;
            break; 
        }
        if (wrong >= 6) {
             SetClr(4,8);
            cout << "You Lose!!! Word was: " << word << endl;
               SetClr(15,8);
            played++; 
            break;  
        }
    }
    saveGame();
    return;
}
bool readInt(int* value) {
    if (!(cin >> *value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    cin.ignore(10000, '\n');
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
           if (!((ch>='A'&&ch<='Z')||(ch>='a'&&ch<='z'))) {
                isWord = false;
                break;
            }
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
void computer_guess(string raw) {
    string secret = "";
    for (int i = 0; i < (int)raw.length(); i++) {
        char c = raw[i];
        if (c >= 'a' && c <= 'z') c -= 32;
        if (c >= 'A' && c <= 'Z') secret += c;
    }
    int n = secret.length();
    if (n == 0) { cout << "Word has no letters!\n"; return; }

    // 2. copy only the words of the same length
    string cand[100];
    int cand_count = 0;
    for (int i = 0; i < word_count; i++)
        if ((int)read_arr[i].length() == n)
            cand[cand_count++] = read_arr[i];

    string shown = "";
    for (int i = 0; i < n; i++) shown += '_';
    bool guessed[26] = {};
    int wrong = 0;

    PrintHangman(0);
    while (true) {
        cout << "\nWords still possible: " << cand_count << endl;
        if (cand_count == 0) {
            cout << "Your word is not in my list!\n";
            break;
        }

        // 3. count in how many words each letter appears
        int freq[26] = {};
        for (int i = 0; i < cand_count; i++) {
            bool seen[26] = {};
            for (int j = 0; j < n; j++) {
                int k = cand[i][j] - 'A';
                if (!seen[k]) { seen[k] = true; freq[k]++; }
            }
        }

        // 4. pick the most common letter not guessed yet
        int best = -1;
        for (int k = 0; k < 26; k++)
            if (!guessed[k] && freq[k] > 0 && (best == -1 || freq[k] > freq[best]))
                best = k;      // ">" keeps the first letter on a tie (A before B)
        if (best == -1) break;

        char ch = (char)('A' + best);
        guessed[best] = true;
        cout << "Computer guesses: " << ch << endl;

        // 5. the secret word answers (the computer never looks at it otherwise)
        bool hit = false;
        for (int i = 0; i < n; i++)
            if (secret[i] == ch) { shown[i] = ch; hit = true; }
        if (hit) cout << "Correct!\n";
        else { cout << "Wrong!\n"; wrong++; }

        // 6. throw away words that cannot be the answer
        int keep = 0;
        for (int i = 0; i < cand_count; i++) {
            bool ok = true;
            for (int j = 0; j < n; j++) {
                if (shown[j] != '_') {
                    if (cand[i][j] != shown[j]) ok = false;
                }
                else if (guessed[cand[i][j] - 'A']) ok = false;
            }
            if (ok) cand[keep++] = cand[i];
        }
        cand_count = keep;

        PrintHangman(wrong);
        cout << " ";
        for (int i = 0; i < n; i++) cout << shown[i] << " ";
        cout << endl;

        if (shown == secret) { cout << "Computer won!!!\n"; break; }
        if (wrong >= 6) { cout << "Computer lost! Word was: " << secret << endl; break; }
    }
}
int main() {
    hijab:
    SetClr(15,8);
    system("cls");
    int catagory;
    srand(time(0));
    int choice;
    Sleep(400);
    cout<<"\n===========================HANGMAN===========================\n";
    Sleep(400);
    hangman_complete();
    Sleep(400);
   cout<<"=============================MENU=============================\n";
   Sleep(400);
   cout<<"1. Play game with random catagory\n";
   Sleep(400);
   cout<<"2. Choose a catagory and play\n";
   Sleep(400);
   cout<<"3. Play with your friend\n";
   Sleep(400);
   cout<<"4. Show Stats\n";
   cout<<"5. Computer Guesser\n";
   while(true){
   cout<<"Enter Your Choice = ";
   if (!readInt(&choice) || choice < 1 || choice > 5) {
    cout<<"Invalid Input!\n";
    continue;
   }
    else 
    break;
    }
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
    Sleep(500);
    // system("cls");
    char again;
    cout<<"Do you want play our cool game again? (Y/N): ";
    cin>>again;
    if (again=='Y'||again=='y')
    {
       goto hijab; 
    }
    else if (again=='N'||again=='n')
    {
        cout<<"Think again Do u really wanna quit? (Y/N)";
        cin>>again;
        if (again=='Y'||again=='y')
        {
            cout<<"BYE!!!!";
            Sleep(400);
            exit;
        }
        else if (again=='N'||again=='n')
        {
            goto hijab;
        }    
    }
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
    Sleep(500);
    // system("cls");
    char again;
    cout<<"Do you want play our cool game again? (Y/N): ";
    cin>>again;
    if (again=='Y'||again=='y')
    {
       goto hijab; 
    }
    else if (again=='N'||again=='n')
    {
        cout<<"Think again Do u really wanna quit? (Y/N)";
        cin>>again;
        if (again=='Y'||again=='y')
        {
            cout<<"BYE!!!!";
            Sleep(400);
            exit;
        }
        else if (again=='N'||again=='n')
        {
            goto hijab;
        }    
    }
    break;
    }
    case 3: {
        string secret=SecretWord();
        SecretWordGuess(secret);
        Sleep(500);
    // system("cls");
    char again;
    cout<<"Do you want play our cool game again? (Y/N): ";
    cin>>again;
    if (again=='Y'||again=='y')
    {
       goto hijab; 
    }
    else if (again=='N'||again=='n')
    {
        cout<<"Think again Do u really wanna quit? (Y/N)";
        cin>>again;
        if (again=='Y'||again=='y')
        {
            cout<<"BYE!!!!";
            Sleep(400);
            exit;
        }
        else if (again=='N'||again=='n')
        {
            goto hijab;
        }    
    }
        break;
    }
    case 4: {
        ShowStats();
        Sleep(500);
    system("cls");
    char again;
    cout<<"Do you want play our cool game again? (Y/N): ";
    cin>>again;
    if (again=='Y'||again=='y')
    {
       goto hijab; 
    }
    else if (again=='N'||again=='n')
    {
        cout<<"Think again Do u really wanna quit? (Y/N)";
        cin>>again;
        if (again=='Y'||again=='y')
        {
            cout<<"BYE!!!!";
            Sleep(400);
            exit;
        }
        else if (again=='N'||again=='n')
        {
            goto hijab;
        }    
    }
        break;
    }
    case 5: {
    cout << "1.Food \n2.Animals \n3.Transportation \n4.Color \n5.Plants\n";
    while (true) {
        cout << "Choose category = ";
        if (!readInt(&catagory) || catagory < 1 || catagory > 5) {
            cout << "Invalid Input!\n";
            continue;
        }
        break;
    }
    read_catagory(catagory);
    if (word_count == 0) {
         cout << "No words found!\n"; break; 
        }

    int pick;
    while (true) {
        cout << "1. Program picks the word\n2. I type my own word\n";
        if (!readInt(&pick) || pick < 1 || pick > 2) {
            cout << "Invalid Input!\n";
            continue;
        }
        break;
    }
    if (pick == 1) 
        computer_guess(read_arr[rand() % word_count]);
    else           
        computer_guess(SecretWord());
    Sleep(500);
    system("cls");
    char again;
    cout<<"Do you want play our cool game again? (Y/N): ";
    cin>>again;
    if (again=='Y'||again=='y')
    {
       goto hijab; 
    }
    else if (again=='N'||again=='n')
    {
        cout<<"Think again Do u really wanna quit? (Y/N)";
        cin>>again;
        if (again=='Y'||again=='y')
        {
            cout<<"BYE!!!!";
            Sleep(400);
            exit;
        }
        else if (again=='N'||again=='n')
        {
            goto hijab;
        }    
    }
}
   }  
}