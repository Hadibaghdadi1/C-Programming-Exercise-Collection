#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define GRID_SIZE 8
#define MAX_MOVES 30
#define MAX_HINTS 3

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point robot;
    Point goal;
    Point path[MAX_MOVES];
    int hintsUsed;
    int movesUsed;
    int gameWon;
} Game;

// Function prototypes
void initializeGame(Game *game);
void displayGrid(Game *game);
int moveRobot(Game *game, char direction);
void giveHint(Game *game);
int calculateDistance(Point p1, Point p2);
void displayPath(Game *game);

int main() {
    Game game;
    char input;
    int validMove;
    
    srand(time(NULL));
    initializeGame(&game);
    
    printf("Robot Navigation Game\n");
    printf("Controls: u(up), d(down), l(left), r(right), h(hint), q(quit)\n");
    printf("Goal: Find the hidden treasure! You have %d moves and %d hints.\n", MAX_MOVES, MAX_HINTS);
    
    while(game.movesUsed < MAX_MOVES && !game.gameWon) {
        displayGrid(&game);
        printf("Moves used: %d/%d, Hints used: %d/%d\n", 
               game.movesUsed, MAX_MOVES, game.hintsUsed, MAX_HINTS);
        printf("Current position: (%d, %d)\n", game.robot.x, game.robot.y);
        printf("Enter command: ");
        scanf(" %c", &input);
        
        input = tolower(input);
        
        switch(input) {
            case 'u':
            case 'd':
            case 'l':
            case 'r':
                validMove = moveRobot(&game, input);
                if(!validMove) {
                    printf("Invalid move, Can't go outside the grid.\n");
                } else {
                    // Check if goal reached
                    if(game.robot.x == game.goal.x && game.robot.y == game.goal.y) {
                        game.gameWon = 1;
                        printf("Congratulation, You found the treasure\n");
                        displayGrid(&game);
                        printf("Moves used: %d\n", game.movesUsed);
                        displayPath(&game);
                    }
                }
                break;
            case 'h':
                giveHint(&game);
                break;
            case 'q':
                printf("Game quit\n");
                return 0;
            default:
                printf("Invalid command\n");
        }
    }
    
    if(!game.gameWon) {
        printf("Game Over, You ran out of moves.\n");
        printf("The treasure was at (%d, %d)\n", game.goal.x, game.goal.y);
    }
    
    return 0;
}

void initializeGame(Game *game) {
    game->robot.x = 0;
    game->robot.y = 0;
    game->goal.x = rand() % GRID_SIZE;
    game->goal.y = rand() % GRID_SIZE;
    
    // Ensure goal is not at starting position
    while(game->goal.x == 0 && game->goal.y == 0) {
        game->goal.x = rand() % GRID_SIZE;
        game->goal.y = rand() % GRID_SIZE;
    }
    
    game->hintsUsed = 0;
    game->movesUsed = 0;
    game->gameWon = 0;
    
    // Initialize path
    game->path[0] = game->robot;
}

void displayGrid(Game *game) {
    printf("\n  ");
    for(int i = 0; i < GRID_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    
    for(int y = GRID_SIZE - 1; y >= 0; y--) {
        printf("%d ", y);
        for(int x = 0; x < GRID_SIZE; x++) {
            if(x == game->robot.x && y == game->robot.y) {
                printf("R ");
            } else if(x == game->goal.x && y == game->goal.y && game->gameWon) {
                printf("G ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int moveRobot(Game *game, char direction) {
    Point newPos = game->robot;
    
    switch(direction) {
        case 'u':
            newPos.y++;
            break;
        case 'd':
            newPos.y--;
            break;
        case 'l':
            newPos.x--;
            break;
        case 'r':
            newPos.x++;
            break;
    }
    
    // Check boundaries
    if(newPos.x < 0 || newPos.x >= GRID_SIZE || newPos.y < 0 || newPos.y >= GRID_SIZE) {
        return 0; // Invalid move
    }
    
    // Update robot position
    game->robot = newPos;
    game->movesUsed++;
    game->path[game->movesUsed] = game->robot;
    
    return 1; // Valid move
}

void giveHint(Game *game) {
    if(game->hintsUsed >= MAX_HINTS) {
        printf("No more hints available\n");
        return;
    }
    
    game->hintsUsed++;
    int distance = calculateDistance(game->robot, game->goal);
    
    printf("Hint %d: ", game->hintsUsed);
    
    if(distance <= 2) {
        printf("You're very close to the treasure\n");
    } else if(distance <= 4) {
        printf("You're getting warmer!\n");
    } else if(distance <= 6) {
        printf("You're still quite far from the treasure.\n");
    } else {
        printf("You're very far from the treasure\n");
    }
    
    // Additional directional hint
    if(game->hintsUsed == 2) {
        if(game->goal.x > game->robot.x) {
            printf("Try going more to the right.\n");
        } else if(game->goal.x < game->robot.x) {
            printf("Try going more to the left.\n");
        }
    }
    
    if(game->hintsUsed == 3) {
        if(game->goal.y > game->robot.y) {
            printf("Try going more upward.\n");
        } else if(game->goal.y < game->robot.y) {
            printf("Try going more downward.\n");
        }
    }
}

int calculateDistance(Point p1, Point p2) {
    return abs(p1.x - p2.x) + abs(p1.y - p2.y); // Manhattan distance
}

void displayPath(Game *game) {
    printf("Your path:\n");
    for(int i = 0; i <= game->movesUsed; i++) {
        printf("Step %d: (%d, %d)\n", i, game->path[i].x, game->path[i].y);
    }
}