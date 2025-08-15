#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Nested structure for personal data
typedef struct {
    int age;
    char firstName[20];
    char surname[20];
    float height;
    float weight;
} PersonalData;

// Main player structure
typedef struct {
    PersonalData personal;
    int gamesPlayed;
    char teamName[30];
    int pointsScored;
    int penaltyMinutes;
} Player;

void displayPlayer(Player p, int playerNum);
void updatePlayer(Player *p, int playerNum);
void saveToFile(Player players[], int size);
void loadFromFile(Player players[], int size);

int main() {
    Player team[6];
    int choice, playerNum;
    
    // Initialize with default values
    for(int i = 0; i < 6; i++) {
        team[i].personal.age = 0;
        strcpy(team[i].personal.firstName, "");
        strcpy(team[i].personal.surname, "");
        team[i].personal.height = 0.0;
        team[i].personal.weight = 0.0;
        team[i].gamesPlayed = 0;
        strcpy(team[i].teamName, "");
        team[i].pointsScored = 0;
        team[i].penaltyMinutes = 0;
    }
    
    loadFromFile(team, 6);
    
    do {
        printf("Ice Hockey Team Management \n");
        printf("1. View Player\n");
        printf("2. Update Player\n");
        printf("3. Save and Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter player number (1-6): ");
                scanf("%d", &playerNum);
                if(playerNum >= 1 && playerNum <= 6) {
                    displayPlayer(team[playerNum-1], playerNum);
                } else {
                    printf("Invalid player number\n");
                }
                break;
            case 2:
                printf("Enter player number (1-6): ");
                scanf("%d", &playerNum);
                if(playerNum >= 1 && playerNum <= 6) {
                    updatePlayer(&team[playerNum-1], playerNum);
                } else {
                    printf("Invalid player number\n");
                }
                break;
            case 3:
                saveToFile(team, 6);
                printf("Data saved successfully\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while(choice != 3);
    
    return 0;
}

void displayPlayer(Player p, int playerNum) {
    printf("Player %d Information \n", playerNum);
    printf("Name: %s %s\n", p.personal.firstName, p.personal.surname);
    printf("Age: %d\n", p.personal.age);
    printf("Height: %.2f cm\n", p.personal.height);
    printf("Weight: %.2f kg\n", p.personal.weight);
    printf("Team: %s\n", p.teamName);
    printf("Games Played: %d\n", p.gamesPlayed);
    printf("Points Scored: %d\n", p.pointsScored);
    printf("Penalty Minutes: %d\n", p.penaltyMinutes);
}

void updatePlayer(Player *p, int playerNum) {
    printf("Updating Player %d \n", playerNum);
    printf("Enter first name: ");
    scanf("%s", p->personal.firstName);
    printf("Enter surname: ");
    scanf("%s", p->personal.surname);
    printf("Enter age: ");
    scanf("%d", &p->personal.age);
    printf("Enter height (cm): ");
    scanf("%f", &p->personal.height);
    printf("Enter weight (kg): ");
    scanf("%f", &p->personal.weight);
    printf("Enter team name: ");
    scanf("%s", p->teamName);
    printf("Enter games played: ");
    scanf("%d", &p->gamesPlayed);
    printf("Enter points scored: ");
    scanf("%d", &p->pointsScored);
    printf("Enter penalty minutes: ");
    scanf("%d", &p->penaltyMinutes);
    printf("Player %d updated successfully!\n", playerNum);
}

void saveToFile(Player players[], int size) {
    FILE *file = fopen("hockey_team.txt", "w");
    if(file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    
    for(int i = 0; i < size; i++) {
        fprintf(file, "%s,%s,%d,%.2f,%.2f,%s,%d,%d,%d\n",
                players[i].personal.firstName,
                players[i].personal.surname,
                players[i].personal.age,
                players[i].personal.height,
                players[i].personal.weight,
                players[i].teamName,
                players[i].gamesPlayed,
                players[i].pointsScored,
                players[i].penaltyMinutes);
    }
    
    fclose(file);
}

void loadFromFile(Player players[], int size) {
    FILE *file = fopen("hockey_team.txt", "r");
    if(file == NULL) {
        printf("No existing data file found. Starting with empty team.\n");
        return;
    }
    
    for(int i = 0; i < size; i++) {
        if(fscanf(file, "%[^,],%[^,],%d,%f,%f,%[^,],%d,%d,%d\n",
                  players[i].personal.firstName,
                  players[i].personal.surname,
                  &players[i].personal.age,
                  &players[i].personal.height,
                  &players[i].personal.weight,
                  players[i].teamName,
                  &players[i].gamesPlayed,
                  &players[i].pointsScored,
                  &players[i].penaltyMinutes) != 9) {
            break;
        }
    }
    
    fclose(file);
}