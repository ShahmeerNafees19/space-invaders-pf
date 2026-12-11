
#include <iostream>
#include <iomanip>
#include <conio.h>
#include <cstdlib>
#include <windows.h>
#include <ctime>
using namespace std;
const int rows = 20;
const int cols = 40;
const int invaderrows = 4;
const int invadercols = 8;
const int maxbullets = 10;
char grid[rows][cols];
char shields[rows][cols];
int spaceshipX = cols / 2;
int spaceshipY = rows - 2;
int playerBulletX = 0;
int playerBulletY = 0;
int playerBulletActive = 0;
int enemyBulletX[maxbullets];
int enemyBulletY[maxbullets];
int enemyBulletActive[maxbullets] = { 0 };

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
void createshields()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            shields[i][j] = ' ';
        }
    }

    for (int j = 7; j <= 11; j++)
    {
        shields[13][j] = '=';
        shields[14][j] = '=';
    }

    for (int j = 17; j <= 21; j++)
    {
        shields[13][j] = '=';
        shields[14][j] = '=';
    }

    for (int j = 27; j <= 31; j++)
    {
        shields[13][j] = '=';
        shields[14][j] = '=';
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

void placeshields(char** screen)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (shields[i][j] == '=')
            {
                screen[i][j] = '=';
            }
        }
    }
}
void placebullets(char** screen)
{
    if (playerBulletActive == 1)
    {
        screen[playerBulletY][playerBulletX] = '*';
    }

    for (int i = 0; i < maxbullets; i++)
    {
        if (enemyBulletActive[i] == 1)
        {
            screen[enemyBulletY[i]][enemyBulletX[i]] = '!';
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

    placeshields(screen);
    placebullets(screen);

    renderscreen(screen, rows, cols, score, lives, wave);

    cout << "\nA = Left | D = Right | SPACE = Shoot | Q = Quit";
}
void shootBullet()
{
    if (playerBulletActive == 0)
    {
        playerBulletX = spaceshipX;
        playerBulletY = spaceshipY - 1;
        playerBulletActive = 1;
    }
}
bool hitInvader(char** invaders, int x, int y,
    int startrow, int startcol)
{
    for (int i = 0; i < invaderrows; i++)
    {
        for (int j = 0; j < invadercols; j++)
        {
            int targetrow = startrow + i;
            int targetcol = startcol + (j * 2);

            if (invaders[i][j] != ' ' &&
                x == targetcol && y == targetrow)
            {
                invaders[i][j] = ' ';
                return true;
            }
        }
    }
    return false;
}
void movePlayerBullet(char** invaders, int& score,
    int startrow, int startcol)
{
    if (playerBulletActive == 0)
    {
        return;
    }
    int newY = playerBulletY - 1;

    if (newY <= 0)
    {
        playerBulletActive = 0;
        return;
    }
    if (shields[newY][playerBulletX] == '=')
    {
        shields[newY][playerBulletX] = ' ';
        playerBulletActive = 0;
        return;
    }

    if (hitInvader(invaders, playerBulletX, newY,
        startrow, startcol))
    {
        score = score + 10;
        playerBulletActive = 0;
        return;
    }

    playerBulletY = newY;
}
void fireInvaderBullet(char** invaders,
    int startrow, int startcol)
{
    int availableCols[invadercols];
    int count = 0;
    for (int j = 0; j < invadercols; j++)
    {
        for (int i = invaderrows - 1; i >= 0; i--)
        {
            if (invaders[i][j] != ' ')
            {
                availableCols[count] = j;
                count++;
                break;
            }
        }
    }
    if (count == 0)
    {
        return;
    }
    int selected = rand() % count;
    int column = availableCols[selected];
    for (int i = invaderrows - 1; i >= 0; i--)
    {
        if (invaders[i][column] != ' ')
        {
            for (int k = 0; k < maxbullets; k++)
            {
                if (enemyBulletActive[k] == 0)
                {
                    enemyBulletX[k] = startcol + (column * 2);
                    enemyBulletY[k] = startrow + i + 1;
                    enemyBulletActive[k] = 1;
                    return;
                }
            }
        }
    }
}
void moveEnemyBullets(int& lives)
{
    for (int i = 0; i < maxbullets; i++)
    {
        if (enemyBulletActive[i] == 1)
        {
            int newY = enemyBulletY[i] + 1;

            if (newY >= rows - 1)
            {
                enemyBulletActive[i] = 0;
                continue;
            }
            if (shields[newY][enemyBulletX[i]] == '=')
            {
                shields[newY][enemyBulletX[i]] = ' ';
                enemyBulletActive[i] = 0;
                continue;
            }
            if (newY == spaceshipY &&
                enemyBulletX[i] == spaceshipX)
            {
                lives--;
                enemyBulletActive[i] = 0;
                spaceshipX = cols / 2;
                system("cls");
                cout << "You were hit! Lives remaining: " << lives;
                Sleep(700);

                continue;
            }
            enemyBulletY[i] = newY;
        }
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
    srand(time(0));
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
    createshields();
    char key = ' ';
    int enemyShotCounter = 0;
    int enemyShotLimit = 20 + rand() % 31;
    int playerBulletCounter = 0;
    int enemyBulletCounter = 0;
    while (lives > 0)
    {
        if (_kbhit())
        {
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
        enemyShotCounter++;
        if (enemyShotCounter >= enemyShotLimit)
        {
            fireInvaderBullet(invaders,
                invaderstartrow, invaderstartcol);
            enemyShotCounter = 0;
            enemyShotLimit = 20 + rand() % 31;
        }
        playerBulletCounter++;
        if (playerBulletCounter >= 2)
        {
            movePlayerBullet(invaders, score,
                invaderstartrow, invaderstartcol);
            playerBulletCounter = 0;
        }
        enemyBulletCounter++;
        if (enemyBulletCounter >= 3)
        {
            moveEnemyBullets(lives);
            enemyBulletCounter = 0;
        }
        drawGame(screen, invaders,
            score, lives, wave,
            invaderstartrow, invaderstartcol);
        Sleep(50);
    }
    if (lives == 0)
    {
        system("cls");
        cout << "\nGAME OVER!";
        cout << "\nFinal Score: " << score;
    }
    cleaningmemory(screen, rows);
    cleaningmemory(invaders, invaderrows);
    return 0;
}
