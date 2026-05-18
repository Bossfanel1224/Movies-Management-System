#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

#define MAX_MOVIES  20
#define MAX_LIST    100

#define WATCHED_FILE "watched.txt"
#define TOWATCH_FILE "towatch.txt"

// --- Colors ---
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"

// --- Structs ---
typedef struct {
    char title[50];
    char description[150];
    char duration[10];
} Movie;
Movie movies[MAX_MOVIES];
int   movieCount = 0;

// --- Helper Functions ---

void enableColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

void clearBuffer() {
    while (getchar() != '\n');
}

void printHeader(const char *title) {
    printf("\n" CYAN "================================" RESET "\n");
    printf(BOLD "  %s\n" RESET, title);
    printf(CYAN "================================\n\n" RESET);
}

void printMovie(int index, Movie m) {
    printf("%d. " GREEN "%s" RESET " (" YELLOW "%s" RESET ")\n",
           index, m.title, m.duration);
    printf("   %s\n\n", m.description);
}

// --- Core Functions ---

void removeFromListByTitle(const char *listFile, const char *title) {
    FILE *file = fopen(listFile, "r");
    if (file == NULL) return;

    char lines[MAX_LIST][220];
    int count = 0;

    while (fgets(lines[count], sizeof(lines[count]), file) != NULL && count < MAX_LIST) {
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }
    fclose(file);

    file = fopen(listFile, "w");
    if (file == NULL) return;

    for (int i = 0; i < count; i++) {
        if (!strstr(lines[i], title)) {
            fprintf(file, "%s\n", lines[i]);
        }
    }
    fclose(file);
}

void loadMovies() {
    char line[220];

    FILE *file = fopen("movies.txt", "r");
    if (file == NULL) {
        printf(RED "Error: Could not open movies.txt!\n" RESET);
        exit(1);
    }

    movieCount = 0;

    while (fgets(line, sizeof(line), file) != NULL && movieCount < MAX_MOVIES) {
        line[strcspn(line, "\n")] = '\0';
        sscanf(line, "%49[^|]|%149[^|]|%9[^\n]",
               movies[movieCount].title,
               movies[movieCount].description,
               movies[movieCount].duration);
        movieCount++;
    }

    fclose(file);
}

void browseMovies() {
    system("cls || clear");
    printHeader("ALL MOVIES");

    for (int i = 0; i < movieCount; i++) {
        printMovie(i + 1, movies[i]);
    }

    printf("Press Enter to return...\n");
    clearBuffer();
}

void searchMovies() {
    system("cls || clear");
    printHeader("SEARCH MOVIES");

    char keyword[50];
    printf("Enter title keyword: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';

    if (strlen(keyword) == 0) {
        printf(RED "Please enter a keyword.\n" RESET);
        printf("Press Enter to return...\n");
        clearBuffer();
        return;
    }

    printf("\nResults for \"" YELLOW "%s" RESET "\":\n\n", keyword);

    int found = 0;
    for (int i = 0; i < movieCount; i++) {
        char titleLow[50], keyLow[50];
        strncpy(titleLow, movies[i].title, sizeof(titleLow));
        strncpy(keyLow, keyword, sizeof(keyLow));
        for (int j = 0; titleLow[j]; j++) titleLow[j] = tolower((unsigned char)titleLow[j]);
        for (int j = 0; keyLow[j];   j++) keyLow[j]   = tolower((unsigned char)keyLow[j]);

        if (strstr(titleLow, keyLow)) {
            printMovie(i + 1, movies[i]);
            found++;
        }
    }

    if (found == 0) {
        printf(RED "No movies found matching \"%s\".\n" RESET, keyword);
    }

    printf("Press Enter to return...\n");
    clearBuffer();
}

void addToList(const char *listFile, const char *listName) {
    system("cls || clear");
    printHeader(listName);

    printf("Available Movies:\n\n");
    for (int i = 0; i < movieCount; i++) {
        printMovie(i + 1, movies[i]);
    }

    int choice;
    while (1) {
        printf("Enter movie number to add (1-%d): ", movieCount);
        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf(RED "Invalid input! Please enter a number.\n" RESET);
            continue;
        }
        if (choice >= 1 && choice <= movieCount) break;
        printf(RED "Please enter a number between 1 and %d.\n" RESET, movieCount);
    }
    clearBuffer();

    const char *otherFile = (listFile == WATCHED_FILE) ? TOWATCH_FILE : WATCHED_FILE;
    const char *otherName = (listFile == WATCHED_FILE) ? "To Watch List" : "Watched List";

    // Block if already in this list
    FILE *check = fopen(listFile, "r");
    if (check != NULL) {
        char line[220];
        while (fgets(line, sizeof(line), check) != NULL) {
            if (strstr(line, movies[choice - 1].title)) {
                fclose(check);
                printf(YELLOW "\"%s\" is already in this list!\n" RESET, movies[choice - 1].title);
                printf("Press Enter to return...\n");
                clearBuffer();
                return;
            }
        }
        fclose(check);
    }

    // If in the other list, remove it from there first
    int movedFromOther = 0;
    FILE *checkOther = fopen(otherFile, "r");
    if (checkOther != NULL) {
        char line[220];
        while (fgets(line, sizeof(line), checkOther) != NULL) {
            if (strstr(line, movies[choice - 1].title)) {
                movedFromOther = 1;
                break;
            }
        }
        fclose(checkOther);
    }
    if (movedFromOther) {
        removeFromListByTitle(otherFile, movies[choice - 1].title);
        printf(MAGENTA "Moved from %s to this list.\n" RESET, otherName);
    }

    FILE *file = fopen(listFile, "a");
    if (file == NULL) {
        printf(RED "Error: Could not open list file!\n" RESET);
        return;
    }
    fprintf(file, "%s|%s|%s\n",
            movies[choice - 1].title,
            movies[choice - 1].duration,
            movies[choice - 1].description);
    fclose(file);

    printf(GREEN "\"%s\" added to %s!\n" RESET, movies[choice - 1].title, listName);
    printf("Press Enter to return...\n");
    clearBuffer();
}

void viewList(const char *listFile, const char *listName) {
    system("cls || clear");
    printHeader(listName);

    FILE *file = fopen(listFile, "r");
    if (file == NULL) {
        printf("The list is empty.\n");
        printf("\nPress Enter to return...\n");
        clearBuffer();
        return;
    }

    char line[220];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char title[50], duration[10], description[150];
        sscanf(line, "%49[^|]|%9[^|]|%149[^\n]", title, duration, description);
        count++;
        printf("%d. " GREEN "%s" RESET " (" YELLOW "%s" RESET ")\n",
               count, title, duration);
        printf("   %s\n\n", description);
    }

    fclose(file);

    if (count == 0) printf("The list is empty.\n");

    printf("Press Enter to return...\n");
    clearBuffer();
}

void deleteFromList(const char *listFile, const char *listName) {
    system("cls || clear");
    printHeader(listName);

    FILE *file = fopen(listFile, "r");
    if (file == NULL) {
        printf("The list is empty.\n");
        printf("\nPress Enter to return...\n");
        clearBuffer();
        return;
    }

    char lines[MAX_LIST][220];
    int count = 0;

    while (fgets(lines[count], sizeof(lines[count]), file) != NULL && count < MAX_LIST) {
        lines[count][strcspn(lines[count], "\n")] = '\0';
        char title[50], duration[10];
        sscanf(lines[count], "%49[^|]|%9[^|]", title, duration);
        printf("%d. " GREEN "%s" RESET " (" YELLOW "%s" RESET ")\n", count + 1, title, duration);
        count++;
    }
    fclose(file);

    if (count == 0) {
        printf("The list is empty.\n");
        printf("\nPress Enter to return...\n");
        clearBuffer();
        return;
    }

    int choice;
    while (1) {
        printf("\nEnter the number to delete (1-%d): ", count);
        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf(RED "Invalid input! Please enter a number.\n" RESET);
            continue;
        }
        if (choice >= 1 && choice <= count) break;
        printf(RED "Please enter a number between 1 and %d.\n" RESET, count);
    }
    clearBuffer();

    // Rewrite file without the deleted entry
    file = fopen(listFile, "w");
    if (file == NULL) {
        printf(RED "Error: Could not update list file!\n" RESET);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (i != choice - 1) {
            fprintf(file, "%s\n", lines[i]);
        }
    }
    fclose(file);

    printf(GREEN "Entry deleted successfully!\n" RESET);
    printf("Press Enter to return...\n");
    clearBuffer();
}

int main() {
    enableColors();
    loadMovies();

    int choice;

    while (1) {
        system("cls || clear");
        printHeader("WATCHED MOVIES MANAGER");

        printf("1. Browse All Movies\n");
        printf("2. Search Movies\n");
        printf("3. Add to " GREEN "Watched List\n" RESET);
        printf("4. Add to " MAGENTA "To Watch List\n" RESET);
        printf("5. View " GREEN "Watched List\n" RESET);
        printf("6. View " MAGENTA "To Watch List\n" RESET);
        printf("7. Delete from a List\n");
        printf("8. Quit\n");
        printf("\nEnter your choice (1-8): ");

        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf(RED "\nInvalid input! Please enter a number between 1 and 8.\n" RESET);
            printf("Press Enter to continue...\n");
            clearBuffer();
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                browseMovies();
                break;
            case 2:
                searchMovies();
                break;
            case 3:
                addToList(WATCHED_FILE, "ADD TO WATCHED LIST");
                break;
            case 4:
                addToList(TOWATCH_FILE, "ADD TO TO WATCH LIST");
                break;
            case 5:
                viewList(WATCHED_FILE, "WATCHED LIST");
                break;
            case 6:
                viewList(TOWATCH_FILE, "TO WATCH LIST");
                break;
            case 7: {
                system("cls || clear");
                printHeader("DELETE FROM A LIST");
                printf("1. " GREEN "Watched List\n" RESET);
                printf("2. " MAGENTA "To Watch List\n" RESET);
                printf("\nChoose list (1-2): ");
                int listChoice;
                if (scanf("%d", &listChoice) != 1 || listChoice < 1 || listChoice > 2) {
                    clearBuffer();
                    printf(RED "Invalid choice.\n" RESET);
                    printf("Press Enter to return...\n");
                    clearBuffer();
                    break;
                }
                clearBuffer();
                if (listChoice == 1)
                    deleteFromList(WATCHED_FILE, "DELETE FROM WATCHED LIST");
                else
                    deleteFromList(TOWATCH_FILE, "DELETE FROM TO WATCH LIST");
                break;
            }
            case 8:
                system("cls || clear");
                printHeader("GOODBYE");
                printf("Thanks for using the Movie Manager!\n");
                return 0;
            default:
                printf(RED "\nInvalid choice! Please enter 1-8.\n" RESET);
                printf("Press Enter to continue...\n");
                clearBuffer();
        }
    }
}
