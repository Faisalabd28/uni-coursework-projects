#include "equipment.h"

// --- Helper Functions ---

// Function to load all equipment from the file
int loadEquipment(EquipmentItem *equipmentList)
{
    FILE *file = fopen("equipment.txt", "r");
    if (file == NULL)
    {
        // File doesn't exist, that's okay for adding the first item
        return 0;
    }

    int count = 0;
    // MODIFIED: Updated fscanf format string for int and double types.
    while (fscanf(file, "%[^,],%[^,],%[^,],%[^,],%d,%d,%lf,%[^,],%d\n",
                  equipmentList[count].id,
                  equipmentList[count].name,
                  equipmentList[count].category,
                  equipmentList[count].specification,
                  &equipmentList[count].qty,
                  &equipmentList[count].minStock,
                  &equipmentList[count].cost,
                  equipmentList[count].supplier,
                  &equipmentList[count].maintenance) == 9)
    {
        count++;
        if (count >= MAX_EQUIPMENT)
        {
            printf("Error: Maximum equipment limit (%d) reached.\n", MAX_EQUIPMENT);
            break;
        }
    }
    fclose(file);
    return count;
}

// Function to save all equipment to the file
void saveEquipment(EquipmentItem *equipmentList, int count)
{
    FILE *file = fopen("equipment.txt", "w");
    if (file == NULL)
    {
        printf("Error: Could not open equipment.txt for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        // MODIFIED: Updated fprintf format string for int and double types.
        fprintf(file, "%s,%s,%s,%s,%d,%d,%.2f,%s,%d\n",
                equipmentList[i].id,
                equipmentList[i].name,
                equipmentList[i].category,
                equipmentList[i].specification,
                equipmentList[i].qty,
                equipmentList[i].minStock,
                equipmentList[i].cost,
                equipmentList[i].supplier,
                equipmentList[i].maintenance);
    }
    fclose(file);
}

int findHighestIdNumber(const EquipmentItem equipmentList[], int count, const char *prefix)
{
    int maxNum = 0;
    int prefixLen = strlen(prefix); // Get the length of the a (e.g., "EQ" -> 2)
    for (int i = 0; i < count; i++)
    {
        // Check if the ID starts with the given prefix
        if (strncmp(equipmentList[i].id, prefix, prefixLen) == 0)
        {
            int num;
            // Extract the number after the prefix (ignores leading zeros)
            if (sscanf(equipmentList[i].id + prefixLen, "%d", &num) == 1)
            {
                if (num > maxNum)
                {
                    maxNum = num; // Keep track of the largest number found
                }
            }
        }
    }
    return maxNum;
}

// This function definition is already correct
int isNameDuplicate(const EquipmentItem equipmentList[], int count, const char *name)
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(equipmentList[i].name, name) == 0)
        {
            return 1; // Duplicate found
        }
    }
    return 0; // No duplicate
}

// --- Function 1: addEquipment ---
void addEquipment()
{
    EquipmentItem equipmentList[MAX_EQUIPMENT];
    int count = loadEquipment(equipmentList);
    char userChoice;

    do
    {
        EquipmentItem newItem = {0};
        char idPrefix[4]; // "EQ" or "TL" plus null terminator
        int nextIdNumber;
        char tempInput[200];

        printf("\n--- Add New Equipment/Tool ---\n");

        do
        {
            printf("Enter ID prefix (EQ for Equipment, TL for Tool): ");
            if (fgets(idPrefix, sizeof(idPrefix), stdin))
            {
                size_t len = strlen(idPrefix);
                if (len > 0 && idPrefix[len - 1] == '\n')
                    idPrefix[len - 1] = '\0'; // remove newline
                for (int i = 0; idPrefix[i]; i++)
                    idPrefix[i] = toupper(idPrefix[i]);
            }
        } while (strcmp(idPrefix, "EQ") != 0 && strcmp(idPrefix, "TL") != 0);

        // Get Name
        printf("Enter Name: ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Name cannot be empty.\n");
                continue;
            }
            strncpy(newItem.name, tempInput, NAME_LENGTH - 1);
            newItem.name[NAME_LENGTH - 1] = '\0';
        }
        else
        {
            printf("Error reading name.\n");
            continue;
        }

        // Check for Duplicate Name
        if (isNameDuplicate(equipmentList, count, newItem.name))
        {
            printf("Error: An item with the name '%s' already exists.\n", newItem.name);
            printf("Do you want to try adding a different item? (y/n): ");
            scanf(" %c", &userChoice);
            while (getchar() != '\n')
                ;
            continue;
        }

        // Get Category
        printf("Enter Category (e.g., Electrical, Mechanical, Tool): ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Category cannot be empty.\n");
                continue;
            }
            strncpy(newItem.category, tempInput, CATEGORY_LENGTH - 1);
            newItem.category[CATEGORY_LENGTH - 1] = '\0';
        }
        else
        {
            printf("Error reading category.\n");
            continue;
        }

        // Get Specification
        printf("Enter Specification (e.g., 30V, 2Kg, 10A): ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Specification cannot be empty.\n");
                continue;
            }
            strncpy(newItem.specification, tempInput, SPEC_LENGTH - 1);
            newItem.specification[SPEC_LENGTH - 1] = '\0';
        }
        else
        {
            printf("Error reading specification.\n");
            continue;
        }

        // Get Quantity
        printf("Enter Quantity: ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Quantity cannot be empty.\n");
                continue;
            }
            newItem.qty = atoi(tempInput); // MODIFIED: Convert string to integer
        }
        else
        {
            printf("Error reading quantity.\n");
            continue;
        }

        // Get Minimum Stock
        printf("Enter Minimum Stock Level: ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Minimum Stock cannot be empty.\n");
                continue;
            }
            newItem.minStock = atoi(tempInput); // MODIFIED: Convert string to integer
        }
        else
        {
            printf("Error reading minimum stock.\n");
            continue;
        }

        // Get Cost
        printf("Enter Cost: ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Cost cannot be empty.\n");
                continue;
            }
            newItem.cost = atof(tempInput); // MODIFIED: Convert string to double
        }
        else
        {
            printf("Error reading cost.\n");
            continue;
        }

        // Get Supplier
        printf("Enter Supplier: ");
        if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
        {
            size_t len = strlen(tempInput);
            if (len > 0 && tempInput[len - 1] == '\n')
                tempInput[len - 1] = '\0';
            if (strlen(tempInput) == 0)
            {
                printf("Error: Supplier cannot be empty.\n");
                continue;
            }
            strncpy(newItem.supplier, tempInput, SUPPLIER_LENGTH - 1);
            newItem.supplier[SUPPLIER_LENGTH - 1] = '\0';
        }
        else
        {
            printf("Error reading supplier.\n");
            continue;
        }

        // Always set Maintenance = 0 (default)
        newItem.maintenance = 0; // MODIFIED: Assign integer directly

        // Generate Unique ID
        nextIdNumber = findHighestIdNumber(equipmentList, count, idPrefix) + 1;
        sprintf(newItem.id, "%s%03d", idPrefix, nextIdNumber);

        // Save to List and File
        if (count < MAX_EQUIPMENT)
        {
            equipmentList[count] = newItem;
            count++;
            saveEquipment(equipmentList, count);
            printf("Success: Added new item '%s' with ID %s.\n", newItem.name, newItem.id);
        }
        else
        {
            printf("Error: Cannot add more items. Maximum limit (%d) reached.\n", MAX_EQUIPMENT);
        }

        // Ask to Add Another
        printf("\nDo you want to add another equipment/tool? (y/n): ");
        scanf(" %c", &userChoice);
        while (getchar() != '\n')
            ;

    } while (userChoice == 'y' || userChoice == 'Y');

    printf("Finished adding equipment/tools.\n");
}

// --- Function 2: displayEquipment ---
void displayEquipment()
{
    EquipmentItem equipmentList[MAX_EQUIPMENT];
    int count = loadEquipment(equipmentList);
    char searchTerm[ID_LENGTH > NAME_LENGTH ? ID_LENGTH : NAME_LENGTH];
    int found = 0;

    if (count == 0)
    {
        printf("\nNo equipment records found.\n");
        return;
    }

    printf("\n--- Search Equipment/Tool ---\n");
    printf("Enter the ID (e.g., EQ01) or Name (e.g., Oscilloscope) to search: ");
    scanf("%99s", searchTerm);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(equipmentList[i].id, searchTerm) == 0)
        {
            printf("\n--- Equipment/Tool Found (by ID) ---\n");
            printf("ID            : %s\n", equipmentList[i].id);
            printf("Name          : %s\n", equipmentList[i].name);
            printf("Category      : %s\n", equipmentList[i].category);
            printf("Specification : %s\n", equipmentList[i].specification);
            printf("Quantity      : %d\n", equipmentList[i].qty);      // MODIFIED
            printf("Min Stock     : %d\n", equipmentList[i].minStock); // MODIFIED
            printf("Cost          : %.2f\n", equipmentList[i].cost);   // MODIFIED
            printf("Supplier      : %s\n", equipmentList[i].supplier);
            printf("Maintenance   : %d\n", equipmentList[i].maintenance); // MODIFIED
            printf("-------------------------------------\n");
            found = 1;
            break;
        }
        else if (strcmp(equipmentList[i].name, searchTerm) == 0)
        {
            printf("\n--- Equipment/Tool Found (by Name) ---\n");
            printf("ID            : %s\n", equipmentList[i].id);
            printf("Name          : %s\n", equipmentList[i].name);
            printf("Category      : %s\n", equipmentList[i].category);
            printf("Specification : %s\n", equipmentList[i].specification);
            printf("Quantity      : %d\n", equipmentList[i].qty);      // MODIFIED
            printf("Min Stock     : %d\n", equipmentList[i].minStock); // MODIFIED
            printf("Cost          : %.2f\n", equipmentList[i].cost);   // MODIFIED
            printf("Supplier      : %s\n", equipmentList[i].supplier);
            printf("Maintenance   : %d\n", equipmentList[i].maintenance); // MODIFIED
            printf("--------------------------------------\n");
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nEquipment/Tool with ID or Name '%s' not found.\n", searchTerm);
    }
}

// --- Function 3: editEquipment ---
void editEquipment()
{
    EquipmentItem equipmentList[MAX_EQUIPMENT];
    int count = loadEquipment(equipmentList);
    char searchTerm[ID_LENGTH > NAME_LENGTH ? ID_LENGTH : NAME_LENGTH];
    int foundIndex = -1;
    int fieldChoice;
    char tempInput[200];

    if (count == 0)
    {
        printf("\nNo equipment records found. Cannot edit.\n");
        return;
    }

    printf("\n--- Edit Equipment/Tool ---\n");
    printf("Enter the ID (e.g., EQ01) or Name (e.g., Oscilloscope) of the item to edit: ");
    scanf("%99s", searchTerm);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(equipmentList[i].id, searchTerm) == 0 || strcmp(equipmentList[i].name, searchTerm) == 0)
        {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1)
    {
        printf("Error: Equipment/Tool with ID or Name '%s' not found.\n", searchTerm);
        return;
    }

    int continueEditing = 1;
    while (continueEditing)
    {
        printf("\n--- Editing Item: %s (%s) ---\n", equipmentList[foundIndex].name, equipmentList[foundIndex].id);
        printf("Current Details:\n");
        printf("  ID            : %s (Not Editable)\n", equipmentList[foundIndex].id);
        printf("  1. Name         : %s\n", equipmentList[foundIndex].name);
        printf("  2. Category     : %s\n", equipmentList[foundIndex].category);
        printf("  3. Specification: %s\n", equipmentList[foundIndex].specification);
        printf("  4. Quantity     : %d\n", equipmentList[foundIndex].qty);      // MODIFIED
        printf("  5. Min Stock    : %d\n", equipmentList[foundIndex].minStock); // MODIFIED
        printf("  6. Cost         : %.2f\n", equipmentList[foundIndex].cost);   // MODIFIED
        printf("  7. Supplier     : %s\n", equipmentList[foundIndex].supplier);
        printf("  8. Maintenance  : %d\n", equipmentList[foundIndex].maintenance); // MODIFIED
        printf("--------------------------------\n");
        printf("Enter the number of the field to edit (1-8) or 0 to save and finish: ");

        if (scanf("%d", &fieldChoice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n')
                ;
            continue;
        }
        while (getchar() != '\n')
            ;

        switch (fieldChoice)
        {
        case 0:
            printf("Saving changes to equipment.txt...\n");
            saveEquipment(equipmentList, count);
            printf("Changes saved successfully for item '%s' (ID: %s).\n", equipmentList[foundIndex].name, equipmentList[foundIndex].id);
            continueEditing = 0;
            break;
        case 1: // Name
            printf("Enter new Name (current: %s): ", equipmentList[foundIndex].name);
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                if (strlen(tempInput) > 0)
                {
                    // Check if the new name already exists in another item
                    if (isNameDuplicate(equipmentList, count, tempInput) && strcmp(tempInput, equipmentList[foundIndex].name) != 0)
                    {
                        printf("Error: An item with the name '%s' already exists. Name not updated.\n", tempInput);
                    }
                    else
                    {
                        strncpy(equipmentList[foundIndex].name, tempInput, NAME_LENGTH - 1);
                        equipmentList[foundIndex].name[NAME_LENGTH - 1] = '\0';
                        printf("Name updated successfully.\n");
                    }
                }
                else
                {
                    printf("Name not updated (empty input).\n");
                }
            }
            else
            {
                printf("Error reading name input.\n");
            }
            break;
        case 2: // Category
            printf("Enter new Category (current: %s): ", equipmentList[foundIndex].category);
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                if (strlen(tempInput) > 0)
                {
                    strncpy(equipmentList[foundIndex].category, tempInput, CATEGORY_LENGTH - 1);
                    equipmentList[foundIndex].category[CATEGORY_LENGTH - 1] = '\0';
                    printf("Category updated successfully.\n");
                }
                else
                {
                    printf("Category not updated (empty input).\n");
                }
            }
            else
            {
                printf("Error reading category input.\n");
            }
            break;
        case 3: // Specification
            printf("Enter new Specification (current: %s): ", equipmentList[foundIndex].specification);
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                strncpy(equipmentList[foundIndex].specification, tempInput, SPEC_LENGTH - 1);
                equipmentList[foundIndex].specification[SPEC_LENGTH - 1] = '\0';
                printf("Specification updated successfully.\n");
            }
            else
            {
                printf("Error reading specification input.\n");
            }
            break;
        case 4:                                                                          // Quantity
            printf("Enter new Quantity (current: %d): ", equipmentList[foundIndex].qty); // MODIFIED
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                if (strlen(tempInput) > 0)
                {
                    equipmentList[foundIndex].qty = atoi(tempInput); // MODIFIED
                    printf("Quantity updated successfully.\n");
                }
                else
                {
                    printf("Quantity not updated (empty input).\n");
                }
            }
            else
            {
                printf("Error reading quantity input.\n");
            }
            break;
        case 5:                                                                                    // Min Stock
            printf("Enter new Minimum Stock (current: %d): ", equipmentList[foundIndex].minStock); // MODIFIED
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                if (strlen(tempInput) > 0)
                {
                    equipmentList[foundIndex].minStock = atoi(tempInput); // MODIFIED
                    printf("Minimum Stock updated successfully.\n");
                }
                else
                {
                    printf("Minimum Stock not updated (empty input).\n");
                }
            }
            else
            {
                printf("Error reading minimum stock input.\n");
            }
            break;
        case 6:                                                                         // Cost
            printf("Enter new Cost (current: %.2f): ", equipmentList[foundIndex].cost); // MODIFIED
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                if (strlen(tempInput) > 0)
                {
                    equipmentList[foundIndex].cost = atof(tempInput); // MODIFIED
                    printf("Cost updated successfully.\n");
                }
                else
                {
                    printf("Cost not updated (empty input).\n");
                }
            }
            else
            {
                printf("Error reading cost input.\n");
            }
            break;
        case 7: // Supplier
            printf("Enter new Supplier (current: %s): ", equipmentList[foundIndex].supplier);
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                strncpy(equipmentList[foundIndex].supplier, tempInput, SUPPLIER_LENGTH - 1);
                equipmentList[foundIndex].supplier[SUPPLIER_LENGTH - 1] = '\0';
                printf("Supplier updated successfully.\n");
            }
            else
            {
                printf("Error reading supplier input.\n");
            }
            break;
        case 8:                                                                                                          // Maintenance
            printf("Enter new Maintenance Status (0=No, 1=Yes) (current: %d): ", equipmentList[foundIndex].maintenance); // MODIFIED
            if (fgets(tempInput, sizeof(tempInput), stdin) != NULL)
            {
                size_t len = strlen(tempInput);
                if (len > 0 && tempInput[len - 1] == '\n')
                    tempInput[len - 1] = '\0';
                if (strcmp(tempInput, "0") == 0 || strcmp(tempInput, "1") == 0)
                {
                    equipmentList[foundIndex].maintenance = atoi(tempInput); // MODIFIED
                    printf("Maintenance Status updated successfully.\n");
                }
                else
                {
                    printf("Invalid input (must be 0 or 1). Update cancelled.\n");
                }
            }
            else
            {
                printf("Error reading maintenance status input.\n");
            }
            break;
        default:
            printf("Invalid choice. Please enter a number between 0 and 8.\n");
            break;
        }
    }
    printf("Finished editing equipment/tool.\n");
}

// --- Function 4: deleteEquipment ---
void deleteEquipment()
{
    EquipmentItem equipmentList[MAX_EQUIPMENT];
    int count = loadEquipment(equipmentList);
    char searchTerm[ID_LENGTH > NAME_LENGTH ? ID_LENGTH : NAME_LENGTH];
    int foundIndex = -1;
    char confirm;
    char itemNameToDelete[NAME_LENGTH];
    char itemIdToDelete[ID_LENGTH];

    if (count == 0)
    {
        printf("\nNo equipment records found. Cannot delete.\n");
        return;
    }

    printf("\n--- Delete Equipment/Tool ---\n");
    printf("Enter the ID (e.g., EQ01) or Name (e.g., Oscilloscope) of the item to delete: ");
    scanf("%99s", searchTerm);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(equipmentList[i].id, searchTerm) == 0 || strcmp(equipmentList[i].name, searchTerm) == 0)
        {
            foundIndex = i;
            strcpy(itemNameToDelete, equipmentList[i].name);
            strcpy(itemIdToDelete, equipmentList[i].id);
            printf("\nItem found:\n");
            printf("  ID            : %s\n", equipmentList[foundIndex].id);
            printf("  Name          : %s\n", equipmentList[foundIndex].name);
            printf("  Category      : %s\n", equipmentList[foundIndex].category);
            printf("  Specification : %s\n", equipmentList[foundIndex].specification);
            printf("  Quantity      : %d\n", equipmentList[foundIndex].qty);      // MODIFIED
            printf("  Min Stock     : %d\n", equipmentList[foundIndex].minStock); // MODIFIED
            printf("  Cost          : %.2f\n", equipmentList[foundIndex].cost);   // MODIFIED
            printf("  Supplier      : %s\n", equipmentList[foundIndex].supplier);
            printf("  Maintenance   : %d\n", equipmentList[foundIndex].maintenance); // MODIFIED
            break;
        }
    }

    if (foundIndex == -1)
    {
        printf("Error: Equipment/Tool with ID or Name '%s' not found.\n", searchTerm);
        return;
    }

    printf("\nAre you sure you want to DELETE this item? This action cannot be undone. (y/n): ");
    scanf(" %c", &confirm);

    if (confirm != 'y' && confirm != 'Y')
    {
        printf("Deletion cancelled.\n");
        return;
    }

    // Perform Deletion
    for (int i = foundIndex; i < count - 1; i++)
    {
        equipmentList[i] = equipmentList[i + 1];
    }
    count--;

    saveEquipment(equipmentList, count);

    printf("Success: Item '%s' (ID: %s) has been permanently deleted.\n",
           itemNameToDelete, itemIdToDelete);

    printf("Finished delete operation.\n");
}

// --- Function 5: printAllEquipment ---
void printAllEquipment()
{
    EquipmentItem equipmentList[MAX_EQUIPMENT];
    int count = loadEquipment(equipmentList);

    if (count == 0)
    {
        printf("\nNo records found in the equipment inventory.\n");
        return;
    }

    printf("\n--- Equipment/Tool Inventory ---\n");
    printf("%-8s %-20s %-15s %-15s %-8s %-10s %-10s %-15s %-12s\n",
           "ID", "Name", "Category", "Specification", "Qty", "Min Stock", "Cost", "Supplier", "Maintenance");
    printf("--------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++)
    {
        // MODIFIED: Updated printf format specifiers for numeric types
        printf("%-8s %-20s %-15s %-15s %-8d %-10d %-10.2f %-15s %-12d\n",
               equipmentList[i].id,
               equipmentList[i].name,
               equipmentList[i].category,
               equipmentList[i].specification,
               equipmentList[i].qty,
               equipmentList[i].minStock,
               equipmentList[i].cost,
               equipmentList[i].supplier,
               equipmentList[i].maintenance);
    }
    printf("--------------------------------------------------------------------------------------------------------------\n");
    printf("Total items: %d\n", count);
}

// --- Bonus Function: checkMaintenanceAlerts ---
void checkMaintenanceAlerts()
{
    EquipmentItem equipmentList[MAX_EQUIPMENT];
    int count = loadEquipment(equipmentList);
    int maintenanceCount = 0;

    if (count == 0)
    {
        printf("No equipment records found. No maintenance check performed.\n");
        return;
    }

    printf("--- Maintenance Alerts ---\n");
    for (int i = 0; i < count; i++)
    {
        // MODIFIED: Changed from string comparison to integer comparison
        if (equipmentList[i].maintenance == 1)
        {
            printf("ALERT: %s (%s) requires maintenance.\n", equipmentList[i].name, equipmentList[i].id);
            maintenanceCount++;
        }
    }

    if (maintenanceCount == 0)
    {
        printf("No equipment currently requires maintenance.\n");
    }
    else
    {
        printf("Total items needing maintenance: %d\n", maintenanceCount);
    }
    printf("--------------------------\n");
}

/**
 * Function 6: main
 * The central part of the Equipment/Tool Management program.
 */
void equipment_menu(void)
{
    int choice;

    printf("\n=================================================\n");
    printf("   Engineering Lab Inventory Management System     \n");
    printf("         (Equipment & Tool Management)           \n");
    printf("=================================================\n");

    printf("\n--- System Startup Check ---\n");
    checkMaintenanceAlerts();
    printf("-----------------------------\n");

    do
    {
        printf("\n--- Equipment & Tool Management Menu ---\n");
        printf("1. Add New Equipment/Tool\n");
        printf("2. Search for Equipment/Tool\n");
        printf("3. Edit Equipment/Tool Details\n");
        printf("4. Delete Equipment/Tool\n");
        printf("5. View All Equipment/Tool Inventory\n");
        printf("6. Exit\n");
        printf("---------------------------------------\n");
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number between 1 and 6.\n");
            while (getchar() != '\n')
                ;
            choice = -1;
        }
        else
        {
            while (getchar() != '\n')
                ;
        }

        switch (choice)
        {
        case 1:
            printf("\n[Action: Add New Equipment/Tool]\n");
            addEquipment();
            break;
        case 2:
            printf("\n[Action: Search for Equipment/Tool]\n");
            displayEquipment();
            break;
        case 3:
            printf("\n[Action: Edit Equipment/Tool Details]\n");
            editEquipment();
            break;
        case 4:
            printf("\n[Action: Delete Equipment/Tool]\n");
            deleteEquipment();
            break;
        case 5:
            printf("\n[Action: View All Equipment/Tool Inventory]\n");
            printAllEquipment();
            break;
        case 6:
            printf("\n--- Exiting System ---\n");
            printf("Thank you for using the Engineering Lab Inventory Management System.\n");
            printf("Goodbye!\n");
            printf("----------------------\n");
            break;
        default:
            if (choice != -1)
            {
                printf("\nInvalid choice. Please enter a number between 1 and 6.\n");
            }
            break;
        }

    } while (choice != 6);
}