#define _CRT_SECURE_NO_WARNINGS
#include "interface.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ---------- Config: file names ---------- */
#define BORROWING_FILE "borrowing.txt"

/* ---------- Forward locals ---------- */
static void clearInputBuffer(void);
static int  splitCSV(char* line, char** tok, int maxTok);
static void trimLine(char* s);





/* =======================================================
   Reports — printed directly to terminal
   ======================================================= */

int generateNormalReport(void) {
    BorrowRecord records[500];
    int i, count = load_all(records, 500);

    if (count == 0) {
        printf("No borrowing data found to generate a report.\n");
        return 0;
    }

    printf("\n=== Normal Report ===\n\n");

    printf("--- Overdue Borrows ---\n");
    for (i = 0; i < count; i++) {
        if (strcmp(records[i].status, "Overdue") == 0) {
            printf("ID: %s, Item: %s, Borrower: %s, Due: %s\n",
                records[i].transactionID, records[i].itemID,
                records[i].borrower, records[i].dueDate);
        }
    }

    printf("\n--- Ongoing Borrows ---\n");
    for (i = 0; i < count; i++) {
        if (strcmp(records[i].status, "Ongoing") == 0 ||
            records[i].returnDate[0] == '-') {
            printf("ID: %s, Item: %s, Borrower: %s, Due: %s\n",
                records[i].transactionID, records[i].itemID,
                records[i].borrower, records[i].dueDate);
        }
    }

    printf("\n--- Borrowing Frequency (All-Time) ---\n");
    {
        char** ids = malloc(count * sizeof(char*));
        int* cnts = (int*)malloc(count * sizeof(int));
        int u = 0, j;

        if (ids && cnts) {
            for (i = 0; i < count; i++) {
                int found = 0;
                for (j = 0; j < u; j++) {
                    if (strcmp(ids[j], records[i].itemID) == 0) {
                        cnts[j]++; found = 1; break;
                    }
                }
                if (!found) {
                    ids[u] = (char*)malloc(strlen(records[i].itemID) + 1);
                    if (ids[u]) {
                        strcpy(ids[u], records[i].itemID);
                        cnts[u] = 1;
                        u++;
                    }
                }
            }
            for (j = 0; j < u; j++) {
                printf("  %s -> %d\n", ids[j], cnts[j]);
                free(ids[j]);
            }
            free(ids); free(cnts);
        }
    }

    printf("\n");
    return 1;
}

int generateMaintenanceReport(void) {
    BorrowRecord records[500];
    int i, count = load_all(records, 500);

    if (count == 0) {
        printf("No borrowing data found to generate a report.\n");
        return 0;
    }

    printf("\n=== Maintenance Report ===\n\n");
    printf("--- Items Returned in Poor Condition ---\n");
    for (i = 0; i < count; i++) {
        if (strcmp(records[i].condition, "Poor") == 0 &&
            strcmp(records[i].status, "Returned") == 0) {
            printf("Item ID: %s, Borrower: %s, Return Date: %s, Penalty: %.2f\n",
                records[i].itemID, records[i].borrower,
                records[i].returnDate, records[i].penalty);
        }
    }

    printf("\n");
    return 1;

}


static int splitCSV(char* line, char** tok, int maxTok) {
    int c = 0;
    char* p = line, * q;
    while (c < maxTok) {
        q = strchr(p, ',');
        if (q) { *q = '\0'; tok[c++] = p; p = q + 1; }
        else { tok[c++] = p; break; }
    }
    return c;
}

static void trimLine(char* s) {
    size_t n;
    if (!s) return;
    n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r' || isspace((unsigned char)s[n - 1]))) {
        s[--n] =    '\0';
    }
}