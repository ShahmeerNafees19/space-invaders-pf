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
/*#include <iostream>
#include <iomanip>
#include <conio.h>

using namespace std;

const int rows = 20;
const int cols = 40;
const int invaderrows = 4;
const int invadercols = 8;

char** creatingscreen(int r, int c)
{
	char** grid = new char* [r];
	for (int i = 0;i < r;i++)
	{
		grid[i] = new char[c];
	}
	return grid;
}

char** creatinginvaders(int ir, int ic)//ir=invaders row;ic=invader col
{
	char** army = new char* [ir];
	for (int i = 0; i < ir; i++)
	{
		army[i] = new char[ic];
		for (int j = 0; j < ic; j++)
		{
			if (i < 2) {
				army[i][j] = 'T';//T is the upper layer of invaders 
			}
			else
			{
				army[i][j] = 'o';//o is the lower layer of invaders 
			}
		}
	}
	return army;
}
void preparegrid(char** screen, int r, int c) {
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			if (i == 0 || i == r - 1 || j == 0 || j == c - 1) {
				screen[i][j] = '#';
			}
			else {
				screen[i][j] = ' ';
			}
		}
	}
}

void placeentities(char** screen, char** invaders, int playerrow, int playercol, int startrow, int startcol) 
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
				if (targetrow > 0 && targetrow < rows - 1 && targetcol > 0 && targetcol < cols - 1) 
				{
					screen[targetrow][targetcol] = invaders[i][j];
				}
			}
		}
	}
} 

void renderscreen(char** screen, int r, int c, int score, int lives, int wave) {
	// moves console cursor to top-left (prevents flicker in loops)
	cout << "\033[H";

	cout << "score: " << score << "   lives: " << lives << "   wave: " << wave << endl;

	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			cout << screen[i][j];
		}
		cout << endl;
	}
}
void cleaningmemory(char** grid, int r) {
	for (int i = 0; i < r; i++) {
		delete[] grid[i];
	}
	delete[] grid;
}

int main() {
	// game state variables
	int score = 0;
	int lives = 3;
	int wave = 1;

	          // entity positions (changing these later creates movement)
	int playerrow = rows - 2;
	int playercol = cols / 2;
	int invaderstartrow = 2;
	int invaderstartcol = 6;

	// allocate dynamic 2d arrays
	char** screen = creatingscreen(rows, cols);
	char** invaders = creatinginvaders(invaderrows, invadercols);

	   // build and display the static frame
	preparegrid(screen, rows, cols);
	placeentities(screen, invaders, playerrow, playercol, invaderstartrow, invaderstartcol);
	renderscreen(screen, rows, cols, score, lives, wave);

	cout << endl << "press 'q' to exit static view..." << endl;

	char key = ' ';
	while (key != 'q' && key != 'Q') // this snippet is to quit code by pressing q or Q
	{
		if (_kbhit()) {
			key = _getch();
		}
	}

	cleaningmemory(screen, rows);
	cleaningmemory(invaders, invaderrows);

	return 0;
}

*/