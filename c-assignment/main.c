#include <stdio.h>
#include "interface.h"

int main(void) {
    mainMenu();   
    return 0;
}


static void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void mainMenu(void) {
    int choice;

    while (1) {
        printf("\n=== Main Inventory System Menu ===\n\n");
        printf("-- Data Management --\n");
        printf("1. Equipment Management \n");
        printf("2. Component & Material Management \n");
        printf("3. Borrowing & Return Management \n\n");
        printf("-- System Reports --\n");
        printf("4. Generate Normal Report\n");
        printf("5. Generate Maintenance Report\n\n");
        printf("0. Exit Program\n");
        printf("==================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            choice = -1; // if user typed letters, force invalid
        }
        clearInputBuffer(); // ALWAYS flush stdin after scanf

        switch (choice) {
        case 1: equipment_menu(); break;
        case 2: component_menu(); break;
        case 3: checkout_menu(); break;
        case 4: generateNormalReport(); break;
        case 5: generateMaintenanceReport(); break;
        case 0: printf("Exiting program. Goodbye!\n"); return;
        default: printf("Invalid choice. Please try again.\n");
        }
    }
}

