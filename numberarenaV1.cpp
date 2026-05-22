#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

// For rand() stuff here: rand() % range + minimum where --> range = maximum - minimum + 1

void intro();
void greetPlayer(string name);
int generateNumber(int max);
void showStats(int round,int lives,int score);
int processGuess(int currentMax);
void processRound(int secretNumber, int guess, int round, int &score, int &lives);
void handleBonusLife(int round, int &lives);
void gameOver(int score);

int main()
{
    srand(time(0));

    intro(); // The Opening Screen

    string name;
    cout << "\nEnter thee Warrior name: " << endl;  // Username input
    cin >> name;

    greetPlayer(name); // Greeting the Player

    // Ask if the user wishes to play
    string choice;
    cout << "\nAre you ready to battle?\n";
    cout << "Type yes to enter the arena\n";
    cout << "Type No to leave\n";
    cin >> choice;

    if (choice == "Yes" || choice == "yes" || choice == "Y" || choice == "y")
    {
        cout << "\nYou have entered the Arena\n";
    }
    else
    {
        cout << "\nArrigatto! Sure to check out next time.\n";
        return 0;
    }

    int baseMax;
    int currentMax;

    cout << "\nChoose Difficulty\n";
    cout << "1. Easy (1-5)\n";
    cout << "2. Normal (1-10)\n";
    cout << "3. Hard (1-15)\n";

    int difficulty;
    cin >> difficulty;

    // For Non-boss rounds
    if (difficulty == 1)
    {
        baseMax = 5;
    }
    else if (difficulty == 2)
    {
        baseMax = 10;
    }
    else
    {
        baseMax = 15;
    }

    int secretNumber;
    int lives = 3;
    int score = 0;
    int round = 1;
    while (lives > 0)
    {
        showStats(round, lives, score);

        if (round % 6 == 0)
        {
            currentMax = 20;
        }
        else
        {
            currentMax = baseMax;
        }
        secretNumber = generateNumber(currentMax);
        int guess = processGuess(currentMax);

        processRound(secretNumber, guess, round, score, lives);
        
        handleBonusLife(round, lives);
        round++;
    }

    gameOver(score);

    cout << "\n*OM*\n";
    return 0;
}

// The intro Function 
void intro()
{
    cout << "========================\n";
    cout << "      NUMBER ARENA\n";
    cout << "========================\n";
}

// The Greet Function
void greetPlayer(string name)
{

    // Welcome the user
    cout << "\nWelcome to the arena, " << name << "!\n";
}

// Number Generator
int generateNumber(int max)
{
    return rand() % max + 1;
}
// Stats
void showStats(int round, int lives, int score)
{
    if (round % 6 == 0)
    {
        cout << "\n===== BOSS ROUND =====\n";
        cout << "The arena trembles by an immense presence...\n ";
    }
    else
    {
        cout << "\n========== ROUND " << round << " ==========\n";
    }
    cout << "\nLives: " << lives;
    cout << "\nScore: " << score << endl;
}

// Guessing
int processGuess(int currentMax)
{
    int guess;

    cout << "\nThe arena has chosen its number.....\n";

    do
    {
        cout << "Enter your guess (1-" << currentMax << "): ";
        cin >> guess;

        if (cin.fail())
        {
            cout << "Numbers only warrior!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        else if (guess < 1 || guess > currentMax)
        {
            cout << "Invalid guess warrior! Stay within range.\n";
        }
    } while (guess < 1 || guess > currentMax);

    return guess;
}

// Procssing Round
void processRound(int secretNumber, int guess, int round, int &score, int &lives)
{
    if (secretNumber == guess)
    {
        if (round % 6 == 0)
        {
            cout << "Victory! The boss has fallen.\n";
            score += 5;
            lives += 3;
        }
        else
        {
            cout << "Victory! You have guessed the number correct.\n";
            score++;
        }
    }
        else
        {
            if (round % 6 == 0)
            {
                cout << "Wrong guess, You lost two lives\n";
                lives -= 2;
            }
            else 
            {
                if (secretNumber < guess)
                {
                    cout << "Too High!\n";
                    lives--;
                }
                else
                {
                    cout << "Too Low!\n";
                    lives--;
                }
                cout << "Wrong guess, You lost a live\n";
            }
        }
}

// Bonus Lives after 5 rounds
void handleBonusLife(int round, int &lives)
{
    if (round % 5 == 0 && round % 6 != 0)
        {
            lives++;
            cout << "The Arena grants you a bonus life!\n";
        }
}

// Game Over
void gameOver(int score)
{
    cout << "\n===== GAME OVER =====\n";
    cout << "Final Score: " << score << endl;
}