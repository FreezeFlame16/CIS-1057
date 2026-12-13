#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ELEMENTS 121  // Indices 1-120 are used; index 0 is ignored

// Structure to hold all 10 required fields for an element
struct Element {
    int atomicNumber;
    char symbol[5];
    char name[25];
    int group;
    int period;
    char block;
    char category[35];
    double atomicMass;
    char configuration[40];
    char shellConfiguration[30];
    int isUsed; // 1 if an element is stored here, 0 if empty
};

// Function Prototypes
void initTable(struct Element table[]);
void loadSampleData(struct Element table[]);
void updatePointerArrays(struct Element table[], struct Element *byGroup[],
                         struct Element *byPeriod[], struct Element *byBlock[],
                         struct Element *byName[], int *count);
void addElement(struct Element table[]);
void printHeader(void);
void printElement(struct Element *e);
void searchByNumber(struct Element table[]);
void searchByNameOrSymbol(struct Element table[]);
void searchByGroup(struct Element *byGroup[], int count);
void searchByPeriod(struct Element *byPeriod[], int count);
void searchByBlock(struct Element *byBlock[], int count);
void searchByMass(struct Element table[]);
void printAllByNumber(struct Element table[]);
void printAllAlphabetical(struct Element *byName[], int count);
int equalsIgnoreCase(const char str1[], const char str2[]);
void removeNewline(char str[]);

int main(void) {
    // Primary array of structs (index = atomic number, 0 is unused)
    struct Element table[MAX_ELEMENTS];

    // Ordered arrays of pointers for fast retrieval and sorting
    struct Element *byGroup[MAX_ELEMENTS];
    struct Element *byPeriod[MAX_ELEMENTS];
    struct Element *byBlock[MAX_ELEMENTS];
    struct Element *byName[MAX_ELEMENTS];

    int totalElements = 0;
    int choice = -1;

    // Initialize empty table, load a few starter elements, and sort pointers
    initTable(table);
    loadSampleData(table);
    updatePointerArrays(table, byGroup, byPeriod, byBlock, byName, &totalElements);

    while (choice != 0) {
        printf("\n========================================\n");
        printf("      PERIODIC TABLE MENU (1 - 120)     \n");
        printf("========================================\n");
        printf("1. Add a new element\n");
        printf("2. Search by Atomic Number\n");
        printf("3. Search by Name or Symbol\n");
        printf("4. Print all elements in a Group\n");
        printf("5. Print all elements in a Period\n");
        printf("6. Print all elements in a Block\n");
        printf("7. Search by Atomic Mass\n");
        printf("8. Print entire table (Atomic Number order)\n");
        printf("9. Print entire table (Alphabetic order)\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline left in the input buffer

        if (choice == 1) {
            addElement(table);
            // Re-sort all pointer arrays after adding a new element
            updatePointerArrays(table, byGroup, byPeriod, byBlock, byName, &totalElements);
        } else if (choice == 2) {
            searchByNumber(table);
        } else if (choice == 3) {
            searchByNameOrSymbol(table);
        } else if (choice == 4) {
            searchByGroup(byGroup, totalElements);
        } else if (choice == 5) {
            searchByPeriod(byPeriod, totalElements);
        } else if (choice == 6) {
            searchByBlock(byBlock, totalElements);
        } else if (choice == 7) {
            searchByMass(table);
        } else if (choice == 8) {
            printAllByNumber(table);
        } else if (choice == 9) {
            printAllAlphabetical(byName, totalElements);
        } else if (choice == 0) {
            printf("Goodbye!\n");
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

/*
 * Sets all slots in the array to empty (isUsed = 0).
 */
void initTable(struct Element table[]) {
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        table[i].atomicNumber = i;
        table[i].isUsed = 0;
    }
}

/*
 * Populates the pointer arrays with addresses of active elements,
 * then uses Bubble Sort to order each pointer array by its target field.
 */
void updatePointerArrays(struct Element table[], struct Element *byGroup[],
                         struct Element *byPeriod[], struct Element *byBlock[],
                         struct Element *byName[], int *count) {
    int n = 0;
    struct Element *temp;

    // Step 1: Collect pointers to every populated struct in the table
    for (int i = 1; i < MAX_ELEMENTS; i++) {
        if (table[i].isUsed == 1) {
            byGroup[n] = &table[i];
            byPeriod[n] = &table[i];
            byBlock[n] = &table[i];
            byName[n] = &table[i];
            n++;
        }
    }
    *count = n;

    // Step 2: Bubble sort byGroup (tie-breaker: atomicNumber)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (byGroup[j]->group > byGroup[j + 1]->group ||
               (byGroup[j]->group == byGroup[j + 1]->group &&
                byGroup[j]->atomicNumber > byGroup[j + 1]->atomicNumber)) {
                temp = byGroup[j];
                byGroup[j] = byGroup[j + 1];
                byGroup[j + 1] = temp;
            }
        }
    }

    // Step 3: Bubble sort byPeriod (tie-breaker: atomicNumber)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (byPeriod[j]->period > byPeriod[j + 1]->period ||
               (byPeriod[j]->period == byPeriod[j + 1]->period &&
                byPeriod[j]->atomicNumber > byPeriod[j + 1]->atomicNumber)) {
                temp = byPeriod[j];
                byPeriod[j] = byPeriod[j + 1];
                byPeriod[j + 1] = temp;
            }
        }
    }

    // Step 4: Bubble sort byBlock (tie-breaker: atomicNumber)
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (byBlock[j]->block > byBlock[j + 1]->block ||
               (byBlock[j]->block == byBlock[j + 1]->block &&
                byBlock[j]->atomicNumber > byBlock[j + 1]->atomicNumber)) {
                temp = byBlock[j];
                byBlock[j] = byBlock[j + 1];
                byBlock[j + 1] = temp;
            }
        }
    }

    // Step 5: Bubble sort byName alphabetically using strcmp
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(byName[j]->name, byName[j + 1]->name) > 0) {
                temp = byName[j];
                byName[j] = byName[j + 1];
                byName[j + 1] = temp;
            }
        }
    }
}

/*
 * Prompts the user for element details and inserts the struct directly
 * into table[atomicNumber].
 */
void addElement(struct Element table[]) {
    int num;
    printf("\nEnter Atomic Number (1-120): ");
    scanf("%d", &num);
    getchar(); // Clear newline

    if (num < 1 || num >= MAX_ELEMENTS) {
        printf("Error: Atomic number must be between 1 and 120.\n");
        return;
    }

    table[num].atomicNumber = num;

    printf("Enter Symbol (e.g., C): ");
    fgets(table[num].symbol, 5, stdin);
    removeNewline(table[num].symbol);

    printf("Enter Name (e.g., Carbon): ");
    fgets(table[num].name, 25, stdin);
    removeNewline(table[num].name);

    printf("Enter Group (1-18, or 0 for Lanthanides/Actinides): ");
    scanf("%d", &table[num].group);
    getchar();

    printf("Enter Period (1-7): ");
    scanf("%d", &table[num].period);
    getchar();

    printf("Enter Block (s, p, d, f): ");
    scanf(" %c", &table[num].block);
    table[num].block = tolower(table[num].block);
    getchar();

    printf("Enter Category (e.g., Nonmetal): ");
    fgets(table[num].category, 35, stdin);
    removeNewline(table[num].category);

    printf("Enter Atomic Mass (e.g., 12.011): ");
    scanf("%lf", &table[num].atomicMass);
    getchar();

    printf("Enter Electron Configuration (e.g., [He] 2s2 2p2): ");
    fgets(table[num].configuration, 40, stdin);
    removeNewline(table[num].configuration);

    printf("Enter Shell Configuration (e.g., 2, 4): ");
    fgets(table[num].shellConfiguration, 30, stdin);
    removeNewline(table[num].shellConfiguration);

    table[num].isUsed = 1;
    printf("Element %s added at index %d!\n", table[num].name, num);
}

/*
 * Prints the column titles for formatted table output.
 */
void printHeader(void) {
    printf("\n%-4s %-5s %-13s %-5s %-6s %-5s %-20s %-9s %-20s %-18s\n",
           "No.", "Sym", "Name", "Grp", "Per", "Blk", "Category", "Mass", "Configuration", "Shells");
    printf("----------------------------------------------------------------------------------------------------------------\n");
}

/*
 * Prints a single element on one cleanly formatted line.
 */
void printElement(struct Element *e) {
    printf("%-4d %-5s %-13s %-5d %-6d %-5c %-20s %-9.3f %-20s %-18s\n",
           e->atomicNumber,
           e->symbol,
           e->name,
           e->group,
           e->period,
           e->block,
           e->category,
           e->atomicMass,
           e->configuration,
           e->shellConfiguration);
}

/*
 * Retrieves an element directly using its atomic number as the array index.
 */
void searchByNumber(struct Element table[]) {
    int num;
    printf("Enter Atomic Number to search: ");
    scanf("%d", &num);
    getchar();

    if (num >= 1 && num < MAX_ELEMENTS && table[num].isUsed == 1) {
        printHeader();
        printElement(&table[num]);
    } else {
        printf("Element with Atomic Number %d not found.\n", num);
    }
}

/*
 * Searches the table for a matching element name or symbol.
 */
void searchByNameOrSymbol(struct Element table[]) {
    char target[25];
    int found = 0;

    printf("Enter Element Name or Symbol: ");
    fgets(target, 25, stdin);
    removeNewline(target);

    for (int i = 1; i < MAX_ELEMENTS; i++) {
        if (table[i].isUsed == 1) {
            if (equalsIgnoreCase(table[i].name, target) ||
                equalsIgnoreCase(table[i].symbol, target)) {
                if (found == 0) {
                    printHeader();
                    found = 1;
                }
                printElement(&table[i]);
            }
        }
    }

    if (found == 0) {
        printf("No element found matching '%s'.\n", target);
    }
}

/*
 * Loops through the sorted byGroup pointer array and prints all matches.
 */
void searchByGroup(struct Element *byGroup[], int count) {
    int targetGroup;
    int found = 0;

    printf("Enter Group number (1-18, or 0 for Lanthanides/Actinides): ");
    scanf("%d", &targetGroup);
    getchar();

    for (int i = 0; i < count; i++) {
        if (byGroup[i]->group == targetGroup) {
            if (found == 0) {
                printHeader();
                found = 1;
            }
            printElement(byGroup[i]);
        }
    }

    if (found == 0) {
        printf("No elements found in Group %d.\n", targetGroup);
    }
}

/*
 * Loops through the sorted byPeriod pointer array and prints all matches.
 */
void searchByPeriod(struct Element *byPeriod[], int count) {
    int targetPeriod;
    int found = 0;

    printf("Enter Period number (1-7): ");
    scanf("%d", &targetPeriod);
    getchar();

    for (int i = 0; i < count; i++) {
        if (byPeriod[i]->period == targetPeriod) {
            if (found == 0) {
                printHeader();
                found = 1;
            }
            printElement(byPeriod[i]);
        }
    }

    if (found == 0) {
        printf("No elements found in Period %d.\n", targetPeriod);
    }
}

/*
 * Loops through the sorted byBlock pointer array and prints all matches.
 */
void searchByBlock(struct Element *byBlock[], int count) {
    char targetBlock;
    int found = 0;

    printf("Enter Block (s, p, d, f): ");
    scanf(" %c", &targetBlock);
    getchar();
    targetBlock = tolower(targetBlock);

    for (int i = 0; i < count; i++) {
        if (byBlock[i]->block == targetBlock) {
            if (found == 0) {
                printHeader();
                found = 1;
            }
            printElement(byBlock[i]);
        }
    }

    if (found == 0) {
        printf("No elements found in Block '%c'.\n", targetBlock);
    }
}

/*
 * Retrieves all elements within a given atomic mass range.
 */
void searchByMass(struct Element table[]) {
    double minMass, maxMass;
    int found = 0;

    printf("Enter minimum Atomic Mass: ");
    scanf("%lf", &minMass);
    printf("Enter maximum Atomic Mass: ");
    scanf("%lf", &maxMass);
    getchar();

    for (int i = 1; i < MAX_ELEMENTS; i++) {
        if (table[i].isUsed == 1 &&
            table[i].atomicMass >= minMass &&
            table[i].atomicMass <= maxMass) {
            if (found == 0) {
                printHeader();
                found = 1;
            }
            printElement(&table[i]);
        }
    }

    if (found == 0) {
        printf("No elements found in that mass range.\n");
    }
}

/*
 * Prints the entire populated table in Atomic Number order (1 to 120).
 */
void printAllByNumber(struct Element table[]) {
    printHeader();
    for (int i = 1; i < MAX_ELEMENTS; i++) {
        if (table[i].isUsed == 1) {
            printElement(&table[i]);
        }
    }
}

/*
 * Prints the entire populated table alphabetically using the byName pointer array.
 */
void printAllAlphabetical(struct Element *byName[], int count) {
    printHeader();
    for (int i = 0; i < count; i++) {
        printElement(byName[i]);
    }
}

/*
 * Helper function: compares two strings ignoring uppercase/lowercase differences.
 * Returns 1 if they match, 0 otherwise.
 */
int equalsIgnoreCase(const char str1[], const char str2[]) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (tolower(str1[i]) != tolower(str2[i])) {
            return 0;
        }
        i++;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
}

/*
 * Helper function: strips the '\n' character added by fgets().
 */
void removeNewline(char str[]) {
    int len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

/*
 * Pre-loads a few sample elements so you can test searching and sorting immediately.
 */
void loadSampleData(struct Element table[]) {
    struct Element h = {1, "H", "Hydrogen", 1, 1, 's', "Nonmetal", 1.008, "1s1", "1", 1};
    struct Element he = {2, "He", "Helium", 18, 1, 's', "Noble Gas", 4.003, "1s2", "2", 1};
    struct Element c = {6, "C", "Carbon", 14, 2, 'p', "Nonmetal", 12.011, "[He] 2s2 2p2", "2, 4", 1};
    struct Element n = {7, "N", "Nitrogen", 15, 2, 'p', "Nonmetal", 14.007, "[He] 2s2 2p3", "2, 5", 1};
    struct Element o = {8, "O", "Oxygen", 16, 2, 'p', "Nonmetal", 15.999, "[He] 2s2 2p4", "2, 6", 1};
    struct Element na = {11, "Na", "Sodium", 1, 3, 's', "Alkali Metal", 22.990, "[Ne] 3s1", "2, 8, 1", 1};
    struct Element fe = {26, "Fe", "Iron", 8, 4, 'd', "Transition Metal", 55.845, "[Ar] 3d6 4s2", "2, 8, 14, 2", 1};
    struct Element au = {79, "Au", "Gold", 11, 6, 'd', "Transition Metal", 196.967, "[Xe] 4f14 5d10 6s1", "2, 8, 18, 32, 18, 1", 1};

    table[1] = h;
    table[2] = he;
    table[6] = c;
    table[7] = n;
    table[8] = o;
    table[11] = na;
    table[26] = fe;
    table[79] = au;
}
