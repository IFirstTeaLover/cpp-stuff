#include <iostream>
#include <conio.h>
#include <windows.h>
#include <string>
#include <random>
#include <fstream>

using namespace std;

bool isInApp = false;

void generateChoices(int choice, int size, const string choices[]) {
    for (int i = 0; i < size; i++) {
        if (i == choice) {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 240);
        }
        cout << i + 1 << ". " << choices[i] << "\n";
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
    }
}

void launchTicTacToe() {
    isInApp = true;
    system("cls");

    cout << "Tic-Tac-Toe: Select position \n \n";

    cout << "   |   |   \n"
         << "-----------\n"
         << "   |   |   \n"
         << "-----------\n"
         << "   |   |   ";
}

void launchCalculator() {
    isInApp = true;
    system("cls");
    long long firstNumber;
    long long secondNumber;

    string calcType;
    string input;

    cout << "First Number? \n";

    cin >> input;

    if (input.find_first_not_of("0123456789") != string::npos) {
        cout << "Not a number! \n Defaulting to 0! \n";
        firstNumber = 0;
    }
    else {
        firstNumber = stoll(input);
    }

    //2.

    cout << "Operator symbol? (-; +; /; *) \n";

    cin >> calcType;

    if (!(calcType == "/" || calcType == "*" || calcType == "-" || calcType == "+")) {
        cout << "Not an operator! \n Defaulting to +! \n";
        calcType = "+";
    }

    //3.

    cout << "Second Number? \n";

    cin >> input;

    if (input.find_first_not_of("0123456789") != string::npos) {
        cout << "Not a number! \n Defaulting to 1! \n";
        secondNumber = 1;
    }
    else {
        secondNumber = stoll(input);
    }

    //Calculating

    cout << "Calculating... \n";

    if (calcType == "+") { cout << firstNumber + secondNumber; }
    else if (calcType == "-") { cout << firstNumber - secondNumber; }
    else if (calcType == "*") { cout << firstNumber * secondNumber; }
    else if (calcType == "/") { cout << firstNumber / secondNumber; }

    cout << "\nPress ESC to exit.";
}

void launchNumberGuesser() {
    isInApp = true;
    system("cls");

    std::random_device rd;

    std::mt19937 gen(rd());

    std::uniform_int_distribution<> distrib(1, 1000);

    int number = distrib(gen);
    int guessingNumber;

    while (true) {
        cout << "\n Pick a number \n";

        cin >> guessingNumber;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a valid number!\n";
            continue;
        }
        if (guessingNumber < number) {
            cout << "The number is bigger than that!";
        }
        else if (guessingNumber > number){
            cout << "The number is smaller than that!";
        }
        else {
            cout << "Congrats! You guessed it!";
            break;
        }
    }
}

void launchToDoList() {
    system("cls");

    ifstream MyReadFile("todolist.txt");

    if (!MyReadFile) {
        ofstream MyReadFile("todolist.txt");
    }

    string myText;

    // Read from the text file
    

    // Use a while loop together with the getline() function to read the file line by line
    while (getline(MyReadFile, myText)) {
        // Output the text from the file
        cout << myText;
    }

    // Close the file
    MyReadFile.close();
}

int main() {
    int choice = 0;
    
    
    const string choices[] = {"Calculator", "Guess the number", "Tic-Tac-Toe (UNFINISHED)", "TODO List", "Exit"};

    int size = sizeof(choices) / sizeof(choices[0]);



    generateChoices(choice, size, choices);

    while (true) {
        int key = _getch();

        if (key == 224 && !isInApp) {
            key = _getch();

            if (key == 72 && choice > 0) {
                    choice--;
                    system("cls");
                    generateChoices(choice, size, choices);
            }
            else if (key == 80 && choice < size - 1) {
                    choice++;
                    system("cls");
                    generateChoices(choice, size, choices);
            }
        }
        else if (key == 13 && !isInApp) {
            switch (choice) {
            case 0: { 
                launchCalculator(); 
                break;
            }
            case 1: {
                launchNumberGuesser();
                break;
            }
            case 2: {
                launchTicTacToe();
                break;
            }
            case 3: {
                launchToDoList();
                break;
            }
            case 4: return 0;
            }
        }
        else if (key == 27) {
            system("cls");
            isInApp = false;
            generateChoices(choice, size, choices);
        }
    }
}

