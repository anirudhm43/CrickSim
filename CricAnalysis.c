
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 11
#define MAX_BOWLERS 5
#define MAX_NAME_LENGTH 30
#define FILE_NAME "Players.txt"
#define RESULT_FILE "match_results.txt"

int possibleScores[] = {0, 1, 2, 3, 4, 6};

typedef enum {
    BATSMAN,
    BOWLER,
    ALL_ROUNDER,
    WICKET_KEEPER
} Role;

typedef union {
    int bestScore;
    char bestSpell[10];
} BestPerformance;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Role role;
    float batting_strike_rate;
    float bowling_economy;
    float average;
    int runs;
    int balls;
    int wickets;
    int isOut;
    int runsConceded;
    int ballsBowled;
    BestPerformance best;
} Player;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Player players[MAX_PLAYERS];
    Player *bowlers[MAX_BOWLERS];
    int bowler_count;
} Team;

typedef struct BallLog {
    char bowler[MAX_NAME_LENGTH];
    char batsman[MAX_NAME_LENGTH];
    int runs;
    struct BallLog *next;
} BallLog;

BallLog *logHead = NULL;

void logBall(const char *bowler, const char *batsman, int runs) {
    BallLog *newLog = (BallLog *)malloc(sizeof(BallLog));  
    strcpy(newLog->bowler, bowler);
    strcpy(newLog->batsman, batsman);
    newLog->runs = runs;
    newLog->next = logHead;
    logHead = newLog;
}

const char *roleToStr(Role r) {
    switch (r) {
        case BATSMAN: return "Batsman";
        case BOWLER: return "Bowler";
        case ALL_ROUNDER: return "All-Rounder";
        case WICKET_KEEPER: return "Wicketkeeper";
        default: return "Unknown";
    }
}

int fetchPlayersFromFile(const char *team_name, Team *team) {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("Error opening file %s!\n", FILE_NAME);
        return 0;
    }

    char line[200];
    int foundTeam = 0, playerCount = 0, bowlerCount = 0;

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "# Team:", 7) == 0) {
            foundTeam = (strstr(line, team_name) != NULL);
            continue;
        }

        if (foundTeam && playerCount < MAX_PLAYERS) {
            char name[MAX_NAME_LENGTH], roleStr[20];
            float battingSR = 0, bowlingEcon = 0, avg = 0;

            sscanf(line, "%[^,], %[^,],", name, roleStr);
            Player *p = &team->players[playerCount];
            strcpy(p->name, name);
            p->runs = p->balls = p->wickets = p->isOut = 0;
            p->runsConceded = p->ballsBowled = 0;

            if (strstr(roleStr, "All-Rounder")) {
    p->role = ALL_ROUNDER;
    sscanf(line, "%[^,], %[^,], %f / %f, %*f / %*f, %f / %[^\n]",
           p->name, roleStr, &p->batting_strike_rate, &p->bowling_economy, &p->average, p->best.bestSpell);
} else if (strstr(roleStr, "Bowler")) {
    p->role = BOWLER;
    sscanf(line, "%[^,], %[^,], %f, %f, %[^\n]",
           p->name, roleStr, &p->bowling_economy, &p->average, p->best.bestSpell);
} else if (strstr(roleStr, "Wicketkeeper")) {
    p->role = WICKET_KEEPER;
    sscanf(line, "%[^,], %[^,], %f, %f, %d",
           p->name, roleStr, &p->batting_strike_rate, &p->average, &p->best.bestScore);
} else {
    p->role = BATSMAN;
    sscanf(line, "%[^,], %[^,], %f, %f, %d",
           p->name, roleStr, &p->batting_strike_rate, &p->average, &p->best.bestScore);
}


            if ((p->role == BOWLER || p->role == ALL_ROUNDER) && bowlerCount < MAX_BOWLERS) {
                team->bowlers[bowlerCount++] = p;
            }

            playerCount++;
        }
    }

    team->bowler_count = bowlerCount;
    fclose(file);
    return (playerCount == MAX_PLAYERS && bowlerCount > 0);
}

void displayTeamDetails(Team *team) {
    printf("\n=== Team: %s ===\n", team->name);
    printf("%-20s %-15s %-15s %-15s\n", "Player", "Role", "Batting SR", "Bowling Econ");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%-20s %-15s %-15.2f %-15.2f\n",
               team->players[i].name, roleToStr(team->players[i].role),
               team->players[i].batting_strike_rate, team->players[i].bowling_economy);
    }
}

void playOver(Player **striker, Player **nonStriker, Player *bowler, Team *battingTeam, int *batsmanIndex) {
    printf("\n%s is bowling...\n", bowler->name);

    for (int i = 0; i < 6; i++) {
        if (*batsmanIndex >= MAX_PLAYERS) {
            printf("All players are out. No new batsman available.\n");
            return;
        }

        int outcome = possibleScores[rand() % 6];
        int isOut = rand() % 7 < 1;

        (*striker)->balls++;
        bowler->ballsBowled++;
        bowler->runsConceded += outcome;
        logBall(bowler->name, (*striker)->name, outcome);

        if (isOut) {
            printf("OUT! %s is dismissed by %s!\n", (*striker)->name, bowler->name);
            (*striker)->isOut = 1;
            bowler->wickets++;
            (*batsmanIndex)++;
            if (*batsmanIndex < MAX_PLAYERS) {
                *striker = &battingTeam->players[*batsmanIndex];
            } else {
                printf("No more batsmen left.\n");
                return;
            }
        } else {
            printf("%s scores %d runs!\n", (*striker)->name, outcome);
            (*striker)->runs += outcome;
            if (outcome % 2 != 0) {
                Player *temp = *striker;
                *striker = *nonStriker;
                *nonStriker = temp;
            }
        }
    }
    //End of over strike rotation
    Player *temp = *striker;
    *striker = *nonStriker;
    *nonStriker = temp;
}

void playMatch(Team *team1, Team *team2) {
    int batsmanIndex = 0;
    Player *striker = &team1->players[batsmanIndex];
    Player *nonStriker = &team1->players[++batsmanIndex];

    for (int over = 0; over < 10; over++) {
        if (batsmanIndex >= MAX_PLAYERS - 1) break;
        printf("\n** Over %d **\n", over + 1);
        for (int i = 0; i < team2->bowler_count; i++) {
            printf("%d. %s\n", i + 1, team2->bowlers[i]->name);
        }
        int choice;
        printf("Select bowler for this over: ");
        scanf("%d", &choice);
        Player *bowler = team2->bowlers[choice - 1];
        playOver(&striker, &nonStriker, bowler, team1, &batsmanIndex);
    }
}

void saveMatchResults(Team *battingTeam, Team *bowlingTeam) {
    FILE *file = fopen(RESULT_FILE, "w");
    if (!file) {
        printf("Error saving results!\n");
        return;
    }
    int totalRuns = 0;
    fprintf(file, "Match Summary:\n\nBatsman Performance\nTeam: %s\n", battingTeam->name);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (battingTeam->players[i].balls > 0) {
            float sr = (battingTeam->players[i].runs / (float)battingTeam->players[i].balls) * 100;
            fprintf(file, "Player: %s, Runs: %d, Balls: %d, SR: %.2f, Out: %s\n",
                    battingTeam->players[i].name, battingTeam->players[i].runs,
                    battingTeam->players[i].balls, sr,
                    battingTeam->players[i].isOut ? "Yes" : "No");
                    totalRuns += battingTeam->players[i].runs;
        }
    }
    fprintf(file, "\nTotal Team Score: %d runs\n\n", totalRuns);
    fprintf(file, "\nBowler Performance\nTeam: %s\n", bowlingTeam->name);
    for (int i = 0; i < bowlingTeam->bowler_count; i++) {
        Player *b = bowlingTeam->bowlers[i];
        float eco = (b->ballsBowled > 0) ? (b->runsConceded / (b->ballsBowled / 6.0)) : 0.0;
        fprintf(file, "Bowler: %s, Wickets: %d, Economy: %.2f\n", b->name, b->wickets, eco);
    }
    fclose(file);
}

int main() {
    Team team1, team2;
    char team1_name[MAX_NAME_LENGTH], team2_name[MAX_NAME_LENGTH];
    srand(time(NULL));  // Random outcomes

    printf("\nSelect Team 1: ");
    scanf("%s", team1_name);
    printf("Select Team 2: ");
    scanf("%s", team2_name);

    if (!fetchPlayersFromFile(team1_name, &team1)) {
        printf("Error loading players for %s!\n", team1_name);
        return 1;
    }
    if (!fetchPlayersFromFile(team2_name, &team2)) {
        printf("Error loading players for %s!\n", team2_name);
        return 1;
    }

    printf("\n** Selected Teams **\n");
    displayTeamDetails(&team1);
    displayTeamDetails(&team2);
    playMatch(&team1, &team2);
    printf("\n** Match simulation complete! **\n");
    saveMatchResults(&team1, &team2);
    return 0;
}
