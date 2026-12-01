
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <cstdlib>
#include <windows.h>
using namespace std;
const int rows = 20;
const int cols = 40;
const int invaderrows = 4;
const int invadercols = 8;
char grid[rows][cols];
int spaceshipX = cols / 2;
int spaceshipY = rows - 2;
char** creatingscreen(int r, int c)
{
    char** screen = new char* [r];

    for (int i = 0; i < r; i++)
    {
        screen[i] = new char[c];
    }

    return screen;
}
char** creatinginvaders(int ir, int ic)
{
    char** army = new char* [ir];
    for (int i = 0; i < ir; i++)
    {
        army[i] = new char[ic];

        for (int j = 0; j < ic; j++)
        {
            if (i < 2)
            {
                army[i][j] = 'T';
            }
            else
            {
                army[i][j] = 'o';
            }
        }
    }

    return army;
}
void makeGrid(char** screen)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (i == 0 || i == rows - 1 ||
                j == 0 || j == cols - 1)
            {
                screen[i][j] = '#';
            }
            else
            {
                screen[i][j] = ' ';
            }
        }
    }
}
void preparegrid(char** screen, int r, int c)
{
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (i == 0 || i == r - 1 ||
                j == 0 || j == c - 1)
            {
                screen[i][j] = '#';
            }
            else
            {
                screen[i][j] = ' ';
            }
        }
    }
}
void placeentities(char** screen, char** invaders,
    int playerrow, int playercol,
    int startrow, int startcol)
{
    screen[playerrow][playercol] = 'H';
    for (int i = 0; i < invaderrows; i++)
    {
        for (int j = 0; j < invadercols; j++)
        {
            if (invaders[i][j] != ' ')
            {
                int targetrow = startrow + i;
                int targetcol = startcol + (j * 2);

                if (targetrow > 0 && targetrow < rows - 1 &&
                    targetcol > 0 && targetcol < cols - 1)
                {
                    screen[targetrow][targetcol] = invaders[i][j];
                }
            }
        }
    }
}
void renderscreen(char** screen, int r, int c,
    int score, int lives, int wave)
{
    system("cls");
    cout << "Score: " << score
        << "   Lives: " << lives
        << "   Wave: " << wave << endl;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            cout << screen[i][j];
        }
        cout << endl;
    }
}
void drawGame(char** screen, char** invaders,
    int score, int lives, int wave,
    int invaderstartrow, int invaderstartcol)
{
    makeGrid(screen);

    placeentities(screen, invaders,
        spaceshipY, spaceshipX,
        invaderstartrow, invaderstartcol);
    renderscreen(screen, rows, cols, score, lives, wave);
    cout << "\nA = Left | D = Right | SPACE = Shoot | Q = Quit";
}
void shootBullet()
{
    for (int i = spaceshipY - 1; i > 0; i--)
    {
        system("cls");
        cout << "Score: 0   Lives: 3   Wave: 1\n";
        for (int j = 0; j < rows; j++)
        {
            for (int k = 0; k < cols; k++)
            {
                if (j == 0 || j == rows - 1 ||
                    k == 0 || k == cols - 1)
                {
                    cout << '#';
                }
                else if (j == spaceshipY && k == spaceshipX)
                {
                    cout << '^';
                }
                else if (j == i && k == spaceshipX)
                {
                    cout << '*';
                }
                else
                {
                    cout << ' ';
                }
            }
            cout << endl;
        }
        Sleep(100);
    }
}
void cleaningmemory(char** screen, int r)
{
    for (int i = 0; i < r; i++)
    {
        delete[] screen[i];
    }
    delete[] screen;
}
int main()
{
    int score = 0;
    int lives = 3;
    int wave = 1;
    int playerrow = rows - 2;
    int playercol = cols / 2;

    int invaderstartrow = 2;
    int invaderstartcol = 6;
    char** screen = creatingscreen(rows, cols);
    char** invaders = creatinginvaders(
        invaderrows, invadercols);

    char key = ' ';
    while (true)
    {
        drawGame(screen, invaders,
            score, lives, wave,
            invaderstartrow, invaderstartcol);
        key = _getch();

        if (key == 'a' || key == 'A')
        {
            if (spaceshipX > 1)
            {
                spaceshipX--;
            }
        }
        else if (key == 'd' || key == 'D')
        {
            if (spaceshipX < cols - 2)
            {
                spaceshipX++;
            }
        }
        else if (key == ' ')
        {
            shootBullet();
        }
        else if (key == 'q' || key == 'Q')
        {
            break;
        }
    }
    cleaningmemory(screen, rows);
    cleaningmemory(invaders, invaderrows);
    return 0;
}
