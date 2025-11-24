#include <iostream> //define major variables and what is needed
#include <windows.h>
using namespace std;

bool gameOver;
int score;
int highestscore = 0;
double multiplier;
double highestmultiplier = 1;
const int width = 30;
const int height = 26;

const int asteroidCount = 20;

int asteroidXarr[asteroidCount], asteroidYarr[asteroidCount];
int rocketX;
int coinX, coinY;
int start = 0;

void Setup() //for simplicity I have this start variable that sees if the user has lost yet, this is so I can reuse the same screen but just not print the game over message so the user can see the controls immediatly
{
    if (start == 0)//sends straight to gameover screen so the user can see controls
    {
        gameOver = true;
    }
    else
    {
        gameOver = false;
    }
    for (int i = 0; i < asteroidCount; i++)
    {
        asteroidXarr[i] = rand() % 18 + 1; //go through the array and randomize the locations of the asteroids, easy because it's stored in an array
        asteroidYarr[i] = 14 + i * 2;
    }
    coinX = rand() % 18 + 1; //randomize coin location as well and set all necessary variables to their inital state
    coinY = 20;
    score = 0;
    multiplier = 1;
    rocketX = 15;
}

void Logic()
{
    int rocketCellX = rocketX / 2; //because everything is in sets of two besides the coin, but the asteroid and ship are, split into /2 cells was simple

    for (int i = 0; i < asteroidCount; i++) //go through all asteroids and check their logic
    {
        if (asteroidYarr[i] < 0) //if they exit out the bottom reset them back to the top with varying heights
        {
            asteroidYarr[i] = rand()%10+30;
            asteroidXarr[i] = rand() % 19 + 1;
        }
        if (asteroidYarr[i] == 2 && (asteroidXarr[i] == rocketCellX || asteroidXarr[i] == rocketCellX)) //check if when the the asteroid is on a Y of two (the y of the rocket) then check if the rocket is with the same X and if so set gameover to true which sends to gameover screen
        {
            gameOver = true;
        }
        asteroidYarr[i]--; //constantly move the asteroids further down
    }

    if (coinY < 0) //all of this is the same logic as the asteroid but when an impact occurs it increases the score multiplier instead of causing a game over
    {
        coinY = 30;
        coinX = rand() % 19 + 1;
    }

    if (coinY == 2 && (coinX == rocketCellX || coinX == rocketCellX + 1))
    {
        multiplier += 0.2;
        coinY = 30;
        coinX = rand() % 19 + 1;
    }

    coinY--;
    score = score + 1 * multiplier; //increase score by the multiplier
}

void Draw()
{
    system("clear"); //clear system then print score and multiplier
    cout << " Score:" << score << "         Multiplier: " << multiplier << endl;

    for (int i = height; i > 2; i--) //for loop that first print a | then checks multiple things
    {
        cout << "|";
        for (int j = 0; j < width / 2; j++)
        {
            bool printed = false;

            for (int k = 0; k < asteroidCount; k++)//for loop that checks if we are the the y and x point of any of the asteroids, and then changes printed to true if it is printed
            {
                if (i == asteroidYarr[k] && j == asteroidXarr[k])
                {
                    cout << "()";
                    printed = true;
                }
            }

            if (i == coinY && j == coinX) //same logic printing a o if it allgins with the coin coordinates
            {
                cout << "o ";
                printed = true;
            }

            if (!printed) //if nothing is printed, print the spaces
                cout << "  ";
        }
        cout << "|\n";
    }

    for (int i = 0; i < rocketX; i++) //after everything we finally print the spot of the rocket and check if it's time to print the rocket based on it's x, since the y is the same we do not worry about its y we know where it is
        cout << " ";
    cout << "<>";
}

void Input()
{
    if (GetAsyncKeyState('A') & 0x8000) //had to do some google on this, because at first i had enum because most games use that but I don't need enum, i just need to have every time a key is pressed, the game does not stop and i simply update some values, which i learned that getAsyncKeyState was the most straightforward way of doing this, but a is left by substracting x d is right by adding to the x
    {
        if (rocketX > 1)
            rocketX -= 2;
    }
    else if (GetAsyncKeyState('D') & 0x8000)
    {
        if (rocketX < 29)
            rocketX += 2;
    }
    else if (GetAsyncKeyState('Q') & 0x8000) //if at any point the user presses q it ends the game and sends to scoreboard
    {
        gameOver = true;
    }
}

int main()
{
    system("clear"); //clear system

    while (true)//keep rerunning because without this when the game ended the terminal will close so i need this
    {
        Setup();

        while (!gameOver)//this is game screen so it's continually being printed without setup because that would reset values, as long as gameover is false
        {
            Draw();
            Input();
            Logic();
            Sleep(100);
        }

        if (highestscore < score)// when gameover happens compare highestvalues and update the highest score and multiplier
            highestscore = score;

        if (highestmultiplier < multiplier)
            highestmultiplier = multiplier;

        system("clear");
        if (start == 1) //this is what i was talking about earlier, I want to just use the game over screen for ease but i do not want to show game over if the user has not lost yet then the game over wont be printed
        {
            cout << "GAME OVER" << endl;
        }
        else //update start so after the first time the user sees game over
        {
            start = 1;
        }
        cout << "press R to restart or Q to quit" << endl //bunch of simple print statements using all the score and multiple and highscore and highestermultiplier variables
             << "Score: " << score << endl;
        cout << "Multiplier: " << multiplier << endl;
        cout << "Highest Score: " << highestscore << endl;
        cout << "Highest Multiplier: " << highestmultiplier << endl;
        cout << "A to go Left, D to go Right" << endl;
        cout << "Avoid the () they are asteroids" << endl;//basic rule explanation
        cout << "Collect the o they are coins to increase score your multiplier";

        while (true) //this could techincally be moved to the input function but because the other values have the ability to mess with the code and I just need two inputs, leaving it here where the user just has these two options is easiest, with the options being quit for end game and r for restart
        {
            if (GetAsyncKeyState('R') & 0x8000)
                break;
            if (GetAsyncKeyState('Q') & 0x8000)
                return 0;

            Sleep(50);
        }
    }
}
