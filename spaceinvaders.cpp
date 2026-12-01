
#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <windows.h>
using namespace std;
const int rows = 15;
const int cols = 30;
char grid[rows][cols];
int spaceshipX = 15;
int spaceshipY = 13;
void makeGrid()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1)
                grid[i][j] = '#';
            else
                grid[i][j] = ' ';
        }
    }
}
void drawGame()
{
    system("cls");
    makeGrid();
    grid[spaceshipY][spaceshipX] = '^';
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << grid[i][j];
        }
        cout << endl;
    }
    cout << "\nA = Left | D = Right | SPACE = Shoot | Q = Quit";
}
void shootBullet()
{
    for (int i = spaceshipY - 1; i > 0; i--)
    {
        drawGame();
        cout << "\n          *";
        Sleep(100);
    }
}
int main()
{
    char key;
    while (true)
    {
        drawGame();
        key = _getch();
        if (key == 'a' || key == 'A')
        {
            if (spaceshipX > 1)
                spaceshipX--;
        }
        else if (key == 'd' || key == 'D')
        {
            if (spaceshipX < cols - 2)
                spaceshipX++;
        }
        else if (key == ' ')
            shootBullet();
        else if (key == 'q' || key == 'Q')
            break;
    }
    return 0;
}
