#include <stdio.h>
#include <stdlib.h>
#include <conio.h>   // For _kbhit() and _getch()
#include <windows.h> // For Sleep()
#include <time.h>    // For srand() and rand()

#define WIDTH 20
#define HEIGHT 20
#define MAX_FRUITS 5

int x, y, score, highScore;
int tailX[100], tailY[100];
int nTail;
int fruitX[MAX_FRUITS], fruitY[MAX_FRUITS];
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
enum eDirection dir;

void Setup() 
{
    dir = STOP;
    x = WIDTH / 2;
    y = HEIGHT / 2;
    score = 0;
    nTail = 0;

    // Random fruit positions
    for (int i = 0; i < MAX_FRUITS; i++) {
        fruitX[i] = rand() % WIDTH;
        fruitY[i] = rand() % HEIGHT;
    }
}

void Draw() 
{
    system("cls");

    // Top border
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    // Game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0)
                printf("#");

            if (i == y && j == x)
                printf("O"); // Snake head
            else 
            {
                int printed = 0;

                // Check if printing tail
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        printf("o");
                        printed = 1;
                        break;
                    }
                }

                // Check if printing fruit
                if (!printed) {
                    for (int f = 0; f < MAX_FRUITS; f++) {
                        if (fruitX[f] == j && fruitY[f] == i) 
                        {
                            printf("F");
                            printed = 1;
                            break;
                        }
                    }
                }

                if (!printed)
                    printf(" ");
            }

            if (j == WIDTH - 1)
                printf("#");
        }
        printf("\n");
    }

    // Bottom border
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    // Score and Guide
    printf("\nScore: %d\n", score);
    printf("High Score: %d\n", highScore);
    printf("\nControls: W (up) | A (left) | S (down) | D (right) | X (exit)\n");
}

void Input() 
{
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
        case 'A':
            dir = LEFT;
            break;
        case 'd':
        case 'D':
            dir = RIGHT;
            break;
        case 'w':
        case 'W':
            dir = UP;
            break;
        case 's':
        case 'S':
            dir = DOWN;
            break;
        case 'x':
        case 'X':
            exit(0);
        }
    }
}

void Logic() 
{
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // Move only if user input
    switch (dir) {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    case STOP:
        // Do nothing
        break;
    }

    // Wall wrap
    if (x >= WIDTH) x = 0; else if (x < 0) x = WIDTH - 1;
    if (y >= HEIGHT) y = 0; else if (y < 0) y = HEIGHT - 1;

    // Self collision
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y) {
            if (score > highScore)
                highScore = score;
            Setup(); // Reset game
            return;
        }
    }

    // Fruit collision
    for (int f = 0; f < MAX_FRUITS; f++) {
        if (x == fruitX[f] && y == fruitY[f]) {
            score += 10;
            nTail++;
            fruitX[f] = rand() % WIDTH;
            fruitY[f] = rand() % HEIGHT;
        }
    }
}

int main() 
{
    srand(time(0)); // Initialize random number generator
    highScore = 0;
    Setup();

    while (1) {
        Draw();
        Input();
        Logic();
        Sleep(100); // Adjust speed
    }
    return 0;
}