#include <iostream>
#include <cstdlib>
#include <conio.h> // Necessary for detecting key presses (_kbhit() and _getch())
#include <windows.h> // Necessary for Sleep() function to control game speed

using namespace std;

// 1. Game map dimensions
const int width = 20;
const int height = 20;

// 2. Snake head and fruit coordinates, and score
int x, y, fruitX, fruitY, score;

// 3. Movement directions
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

// 4. Setup function to initialize variables
void Setup() {
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
}

// 5. Draw function to render the game map
void Draw() {
    system("cls");

    // Top wall
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    // Side walls, snake head, and fruit
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0)
                cout << "#"; // Left wall

            if (i == y && j == x)
                cout << "O"; // Snake Head
            else if (i == fruitY && j == fruitX)
                cout << "F"; // Fruit
            else
                cout << " ";

            if (j == width - 1)
                cout << "#"; // Right wall
        }
        cout << endl;
    }

    // Bottom wall
    for (int i = 0; i < width + 2; i++)
        cout << "#";
    cout << endl;

    cout << "Score: " << score << endl;
    cout << "Use W (Up), S (Down), A (Left), D (Right) to move!" << endl;
}

// 6. Input function to read keyboard keys
void Input() {
    if (_kbhit()) { // If a key is pressed
        switch (_getch()) {
        case 'a':
            dir = LEFT;
            break;
        case 'd':
            dir = RIGHT;
            break;
        case 'w':
            dir = UP;
            break;
        case 's':
            dir = DOWN;
            break;
        case 'x': // Press X to exit the game
            exit(0);
            break;
        }
    }
}

// 7. Logic function to update positions and movement
void Logic() {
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
    case 'p':
        dir = STOP; // Pause the game
        break;
    case 'x':
        exit(0); // Exit the game
        break;
    }
        
  

    // If the snake eats the fruit
    if (x == fruitX && y == fruitY) {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
    }
}

// 8. Main function containing the Game Loop
int main() {
    Setup();

    // The Game Loop: Keeps the game running until you close it
    while (true) {
        Draw();
        Input();
        Logic();
        Sleep(100); // Controls the speed of the snake (100 milliseconds)
    }

    return 0;
