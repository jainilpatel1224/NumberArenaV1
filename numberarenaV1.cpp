#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

// For rand() stuff here: rand() % range + minimum where --> range = maximum - minimum + 1


class Player
{
    public:
    string name;
    int lives;
    int score;

    void takeDamage(int amount);
    void addScore(int amount);
    void addLife(int amount);
}; 

class Game
{
    public:
    string lore;
    string choice;
    int baseMax;
    int currentMax;
    int round;
    int secretNumber;

    void intro();
    void greetPlayer(Player &player);
    int generateNumber(int max);
    void run(Player &player);
    void processRound(Player &player, int guess);
    int processGuess(int currentMax);
    void showStats(Player &player);
    void handleBonusLife(Player &player);
    void gameOver(Player &player);
};

int main()
{
    srand(time(0));

    Player player;
    Game game;

    player.lives = 3;
    player.score = 0;

    game.run(player);

    cout << "\n*OM*\n";
    return 0;
}

// The intro Function 
void Game::intro()
{
    cout << "========================\n";
    cout << "      NUMBER ARENA\n";
    cout << "========================\n";
}

// Greeting the Player
void Game::greetPlayer(Player &player)
{
    cout << "Enter thy name, warrior: ";
    cin >> player.name;
    cout << "Welcome to the Number Arena, " << player.name << "!\n";
    cout << "Do you wish to hear the lore of the Number Arena? (Yes/No): ";
    cin >> lore;
    if (lore == "Yes" || lore == "yes" || lore == "Y" || lore == "y")
    {
        // I'll decide the lore later, but for now, just leaving this here.
        cout << "Lore will be added soon! Stay tuned for the legendary tales of the Number Arena!\n";
    }
    else
    {
        cout << "Thy quest is to guess the secret number chosen by the arena.\n";
        cout << "Survive as long as much as you can and achieve the highest score brave warrior!\n";
    }
    cout << "Are you ready to enter the arena warrior? (Yes/No): ";
    cin >> choice;
    if (choice == "Yes" || choice == "yes" || choice == "Y" || choice == "y")
    {
        cout << "Let the game begin!\n"; //Shankh naad...
    }
    else
    {
        cout << "Arigattoo! sure to check out next time!\n";
        exit(0);
    }
}

// Damage, Score, and Lives functions
void Player::takeDamage(int amount)
{
    lives -= amount;
}

void Player::addScore(int amount)
{
    score += amount;
}

void Player::addLife(int amount)
{
    lives += amount;
}

// Number Generator
int Game::generateNumber(int max)
{
    return rand() % max + 1;
}
// Stats
void Game::showStats(Player &player)
{
    if (round % 6 == 0)
    {
        cout << "\n+~~~~~~~~~~~~~~~~~~~~~~~~+\n";
        cout << "\n|====== BOSS ROUND ======|\n";
        cout << "\n+~~~~~~~~~~~~~~~~~~~~~~~~+\n";
        cout << "The arena trembles by an immense presence...Zehahahahaha\n ";
    }
    else
    {
        cout << "\n========== ROUND " << round << " ==========\n";
    }
    cout << "\nLives: " << player.lives;
    cout << "\nScore: " << player.score << endl;
}

// Guessing
int Game::processGuess(int currentMax)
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
void Game::processRound(Player &player, int guess)
{
    if (secretNumber == guess)
    {
        if (round % 6 == 0)
        {
            cout << "The boss has fallen! Victory!\n";
            cout << "Arena rewards you for your triumph!\n";
            player.addScore(5);
            player.addLife(3);
        }
        else
        {
            cout << "Correct guess warrior!\n";
            player.addScore(1);
        }
    }
    else
    {
        if (round % 6 == 0)
        {
            cout << "The boss strikes you with a powerful blow!\n";
            player.takeDamage(2);
        }
        else
        {
            if (guess < secretNumber)
            {
                cout << "Too low! The arena laughs on your naive attempt.\n";
                player.takeDamage(1);
            }
            else
            {
                cout << "Too high! The arena scoffs at your overconfidence.\n";
                player.takeDamage(1);
            }
        }
    }
}

// Bonus Lives after 5 rounds
void Game::handleBonusLife(Player &player)
{
    if (round % 5 == 0 && round % 6 != 0)
        {
            player.addLife(1);
            cout << "\nThe arena grants you a bonus life for your perseverance!\n";
        }
}

// Game Over
void Game::gameOver(Player &player)
{
    cout << "\n===== GAME OVER =====\n";
    cout << "Fare thee well, brave warrior. Until we meet again in the arena...\n";
    cout << "Final Score: " << player.score << endl;
}

//The Game
void Game::run(Player &player)
{
    round = 1;

    intro();
    greetPlayer(player);
    cout << "\nChoose Difficulty\n";
    cout << "1. Easy (1-5)\n";
    cout << "2. Normal (1-10)\n";
    cout << "3. Hard (1-15)\n";

    int difficulty;
    cin >> difficulty;

    if (difficulty == 1) baseMax = 5;
    else if (difficulty == 2) baseMax = 10;
    else baseMax = 15;

    while (player.lives > 0)
    {
        showStats(player);

        if (round % 6 == 0)
            currentMax = 20;
        else
            currentMax = baseMax;

        secretNumber = generateNumber(currentMax);

        int guess = processGuess(currentMax);

        processRound(player, guess);

        handleBonusLife(player);

        round++;
    }

    gameOver(player);
}