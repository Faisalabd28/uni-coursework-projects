#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"

/* This function is to search for a certain line of data accourding to the data recived to it and seved in searchitem variable
that is specific for an item in the components_materials.txt file and return a struct to the function that called it.*/

struct data
searchitem(const char *searchName)
{
    struct data found;
    found.id[0] = '\0';
    FILE *fp = fopen("components_materials.txt", "r");
    if (!fp)
    {
        printf("File not found or is empty.\n");
        return found;
    }
    char line[512];
    while (fgets(line, sizeof(line), fp))
    {
        struct data temp;
        if (sscanf(line, "%19[^,],%49[^,],%49[^,],%99[^,],%d,%d,%f,%49[^,],%d",
                   temp.id, temp.name, temp.category, temp.specification,
                   &temp.qty, &temp.minStock, &temp.unitPrice, temp.supplier,
                   &temp.maintenanceCount) == 9)
        {
            if (strcmp(temp.name, searchName) == 0 || strcmp(temp.id, searchName) == 0)
            {
                found = temp;
                break;
            }
        }
    }
    fclose(fp);
    return found;
}

//=================================================================================================================

/* Uses the searchitem function to search for the needed line of data from the components_materials.txt file
and then print it */

int search()
{
    char item[50];
    printf("\nEnter item name or ID to search: ");
    if (fgets(item, sizeof(item), stdin))
    {
        item[strcspn(item, "\n")] = '\0';
    }

    struct data r = searchitem(item);
    if (r.id[0] != '\0')
    {
        printf("Found:\n");
        printf("ID: %s\n", r.id);
        printf("Name: %s\n", r.name);
        printf("Category: %s\n", r.category);
        printf("Specification: %s\n", r.specification);
        printf("Qty: %d\n", r.qty);
        printf("MinStock: %d\n", r.minStock);
        printf("UnitPrice: %.2f\n", r.unitPrice);
        printf("Supplier: %s\n", r.supplier);

        if (strcmp(r.category, "Component") == 0)
        {
            printf("Maintenance Count: %d\n", r.maintenanceCount);
        }
        else
        {
            printf("Maintenance Count: null\n");
        }
    }
    else
    {
        printf("Item not found.\n");
    }

    return 0;
}

//=================================================================================================================

/* the funciton would use the searchitem funciton while seding it the id or name of the certain item
that the user wants to edit the data of. it doesnt allow the id to be changed*/

int edit()
{
    char item[50];
    printf("\nEnter the item name or ID to edit: ");
    if (fgets(item, sizeof(item), stdin))
    {
        item[strcspn(item, "\n")] = '\0';
    }

    struct data r = searchitem(item);
    if (r.id[0] == '\0')
    {
        printf("Item not found.\n");
        return 0;
    }

    char originalId[20];
    strcpy(originalId, r.id);

    int hasMaintenance = (strcmp(r.category, "Component") == 0);

    int choice;
    char buffer[100];

    while (1)
    {
        printf("\nFound:\n");
        printf("ID: %s (Cannot be changed)\n", r.id);
        printf("1)Name: %s\n", r.name);
        printf("Category: %s (Cannot be changed)\n", r.category); // locked
        printf("2)Specification: %s\n3)Qty: %d\n4)MinStock: %d\n5)UnitPrice: %.2f\n6)Supplier: %s\n",
               r.specification, r.qty, r.minStock, r.unitPrice, r.supplier);

        if (hasMaintenance)
        {
            printf("7)Maintenance Count: %d\n", r.maintenanceCount);
        }
        printf("0)Finish editing\n");

        printf("Choose what data you want to change (0-%d): ", hasMaintenance ? 7 : 6);
        if (!fgets(buffer, sizeof(buffer), stdin))
            break;
        sscanf(buffer, "%d", &choice);

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
        {
            char newName[50];
            printf("Enter new Name: ");
            fgets(newName, sizeof(newName), stdin);
            newName[strcspn(newName, "\n")] = '\0';

            // --- Uniqueness Check ---
            FILE *checkFp = fopen("components_materials.txt", "r");
            if (!checkFp)
            {
                printf("File error.\n");
                return 0;
            }
            int duplicate = 0;
            char line[512], tempId[20], tempName[50];
            while (fgets(line, sizeof(line), checkFp))
            {
                sscanf(line, "%19[^,],%49[^,]", tempId, tempName);
                if (strcmp(tempId, originalId) != 0 && strcmp(tempName, newName) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }
            fclose(checkFp);

            if (duplicate)
            {
                printf("Error: Name '%s' is already taken. Keeping old name.\n", newName);
            }
            else
            {
                strcpy(r.name, newName);
            }
            break;
        }
        case 2: // specification (shifted index since category is locked)
            printf("Enter new Specification: ");
            fgets(r.specification, sizeof(r.specification), stdin);
            r.specification[strcspn(r.specification, "\n")] = '\0';
            break;
        case 3:
            printf("Enter new Qty: ");
            if (fgets(buffer, sizeof(buffer), stdin))
                sscanf(buffer, "%d", &r.qty);
            break;
        case 4:
            printf("Enter new MinStock: ");
            if (fgets(buffer, sizeof(buffer), stdin))
                sscanf(buffer, "%d", &r.minStock);
            break;
        case 5:
            printf("Enter new UnitPrice: ");
            if (fgets(buffer, sizeof(buffer), stdin))
                sscanf(buffer, "%f", &r.unitPrice);
            break;
        case 6:
            printf("Enter new Supplier: ");
            fgets(r.supplier, sizeof(r.supplier), stdin);
            r.supplier[strcspn(r.supplier, "\n")] = '\0';
            break;
        case 7:
            if (hasMaintenance)
            {
                printf("Enter new Maintenance Count: ");
                if (fgets(buffer, sizeof(buffer), stdin))
                    sscanf(buffer, "%d", &r.maintenanceCount);
            }
            else
            {
                printf("Invalid choice.\n");
            }
            break;
        default:
            printf("Invalid choice.\n");
        }
    }

    // --- Rewrite the file ---
    FILE *fp = fopen("components_materials.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!fp || !temp)
    {
        printf("File error.\n");
        return 0;
    }

    char line[512];
    while (fgets(line, sizeof(line), fp))
    {
        char tempId[20];
        sscanf(line, "%19[^,]", tempId);

        if (strcmp(tempId, originalId) == 0)
        {
            fprintf(temp, "%s,%s,%s,%s,%d,%d,%.2f,%s,%d\n",
                    r.id, r.name, r.category, r.specification,
                    r.qty, r.minStock, r.unitPrice, r.supplier, r.maintenanceCount);
        }
        else
        {
            fputs(line, temp);
        }
    }

    fclose(fp);
    fclose(temp);
    remove("components_materials.txt");
    rename("temp.txt", "components_materials.txt");

    printf("Record updated successfully!\n");
    return 0;
}

//=================================================================================================================

/* this function will read all the records that are stored in the components_materials.txt file and save them
    into a dynamically allocated array (array that would increase in seize depending how large
    the data gonna be sotred in it) of type struct data. it does this by opening the file
    and reading it line by line into a buffer. each line will then be separated by commas in between the diffrent data
    and saved into a temporary struct data variable. after that, the function will reallocate the
    array to make space for the new record, copy the temporary struct into the array, and
    increase the size count. once all lines are read, the file is closed and the function
    returns the array of structs while also updating the count variable with the number of
    records that were read. if the file cannot be opened or memory allocation fails, the
    function will return NULL and set count to 0. the array is saved in an array and what is retured
    to the function is the pointer of it*/

struct data *getall(int *count)
{
    FILE *fp = fopen("components_materials.txt", "r");
    if (!fp)
    {
        *count = 0;
        return NULL;
    }

    struct data *array = NULL;
    int size = 0;
    char line[512];

    while (fgets(line, sizeof(line), fp))
    {
        struct data temp;
        if (sscanf(line, "%19[^,],%49[^,],%49[^,],%99[^,],%d,%d,%f,%49[^,],%d",
                   temp.id, temp.name, temp.category, temp.specification,
                   &temp.qty, &temp.minStock, &temp.unitPrice, temp.supplier,
                   &temp.maintenanceCount) == 9)
        {

            struct data *newArray = realloc(array, (size + 1) * sizeof(struct data));
            if (!newArray)
            {
                printf("Reallocation failed!\n");
                free(array);
                fclose(fp);
                *count = 0;
                return NULL;
            }
            array = newArray;
            array[size] = temp;
            size++;
        }
    }

    fclose(fp);
    *count = size;
    return array;
}

//=================================================================================================================

/* use the getall function to get the array of the stuct data that have all the data of the components_materials.txt
and then go over at each record and print it. */

void printAll()
{
    int count;
    struct data *records = getall(&count);

    if (!records || count == 0)
    {
        printf("No records found.\n");
        if (records)
            free(records); // Free memory even if count is 0
        return;
    }

    /* printing a header for the data*/
    printf("\n%-10s %-20s %-15s %-25s %-5s %-8s %-10s %-20s %-12s\n",
           "ID", "Name", "Category", "Specification", "Qty", "MinStock", "UnitPrice", "Supplier", "Maintenance");
    printf("-------------------------------------------------------------------------------------------------------------------------------------\n");

    /* printing the material with a null feild at the end as the dont have the maintaince field*/
    for (int i = 0; i < count; i++)
    {
        if (strcmp(records[i].category, "Material") == 0)
        {
            printf("%-10s %-20s %-15s %-25s %-5d %-8d %-10.2f %-20s %-12s\n",
                   records[i].id, records[i].name, records[i].category, records[i].specification,
                   records[i].qty, records[i].minStock, records[i].unitPrice, records[i].supplier, "null");
        }
        else
        {
            printf("%-10s %-20s %-15s %-25s %-5d %-8d %-10.2f %-20s %-12d\n",
                   records[i].id, records[i].name, records[i].category, records[i].specification,
                   records[i].qty, records[i].minStock, records[i].unitPrice, records[i].supplier, records[i].maintenanceCount);
        }
    }
    free(records);
}

//=================================================================================================================

/* use the getall funcition that would return all the data in the components_materials.txt file is the array of the
struct data and then open the file and rewrite it line by line using the data from the array
recived except the line of data that we want to delete that is sepecfied by the user using its id*/

int deleteItem(const char *targetIdentifier)
{
    int count = 0;
    struct data *records = getall(&count);
    if (!records)
    {
        printf("No records to delete from.\n");
        return 0;
    }

    FILE *fp = fopen("components_materials.txt", "w");
    if (!fp)
    {
        printf("Error opening file for writing.\n");
        free(records);
        return 0;
    }

    int found = 0;
    for (int i = 0; i < count; i++)
    {
        // Check if either the ID or the Name matches the target identifier
        if (strcmp(records[i].id, targetIdentifier) == 0 || strcmp(records[i].name, targetIdentifier) == 0)
        {
            found = 1;
            continue; // Skip writing this record to delete it
        }

        fprintf(fp, "%s,%s,%s,%s,%d,%d,%.2f,%s,%d\n",
                records[i].id, records[i].name, records[i].category,
                records[i].specification, records[i].qty, records[i].minStock,
                records[i].unitPrice, records[i].supplier, records[i].maintenanceCount);
    }

    fclose(fp);
    free(records);

    if (found)
    {
        printf("Record '%s' deleted successfully.\n", targetIdentifier);
    }
    else
    {
        printf("No record found with ID or Name '%s'.\n", targetIdentifier);
    }
    return found;
}

//=================================================================================================================

/* this function is used to add a new record into the system. it first loads all the
    existing records from the txt file into a linked list useing the getall function.
    after that, it goes through the list to find the highest id number used so far for
    both materials (MT) and components (CP), so that the new item can be assigned a correct
    and unique id by using 2 variables that are intiated to zero and add up each time it read
    a line of data.

    once the current max ids are found, the function asks the user to input all the details
    for the new item such as name, category, specification, quantity, minimum stock, unit price,
    and supplier. if the item belongs to the component category, the user is also asked to
    provide the maintenance count. based on the category, the function automatically generates
    the new id either as MTxxx or CPxxx.

    the new item is then added into the linked list. after that, the entire linked list
    (including the new item / items) is written back into the txt file, replacing the old data.
    once saving is complete, all the nodes of the linked list are freed to prevent any memory leaks.

    finally, the function prints a  message with the new id and asks the user whether
    they want to add another record.  all of this is in a do while loop, after the first item
    if he didtn want to add more he would exit the loop. */

int addItem()
{
    struct Node
    {
        struct data item;
        struct Node *next;
    }; // the data of the node is type struct data which would be filled up from the data from the getall function

    char choice[5];
    do
    {
        int count;
        struct data *records = getall(&count);

        struct Node *head = NULL, *tail = NULL;
        // Loop through all existing records and build them into a linked list
        for (int i = 0; i < count; i++)
        {
            struct Node *newNode = malloc(sizeof(struct Node));
            if (!newNode)
            {
                printf("Memory allocation failed.\n");
                if (records)
                    free(records);
                return 1;
            }

            // Copy the recorded data from the array gained form getall into the new node. At first, the new node does not link to anything
            newNode->item = records[i];
            newNode->next = NULL;

            // If this is the very first node both the variables of type struct node head and tail would be the first node
            if (!head)
                head = tail = newNode;
            else
            {
                // if it isnt the first node link the new node after the current tail that would constantly be updated to become the last node after linking it to the last one
                tail->next = newNode;
                tail = newNode;
            }
        }

        if (records)
            free(records);

        /* adding the data for the new item in the form of stuct data*/
        struct data newItem;
        char buffer[100]; // Buffer for safe numeric input


        printf("\nEnter Name: ");
        fgets(newItem.name, sizeof(newItem.name), stdin);
        newItem.name[strcspn(newItem.name, "\n")] = '\0';
        if (newItem.supplier[0] == '\0') strcpy(newItem.supplier, " ");

        // Check for unique name before proceeding
        struct data existingItem = searchitem(newItem.name);
        if (existingItem.id[0] != '\0')
        {
            printf("Error: An item with the name '%s' already exists.\n", newItem.name);
            printf("Do you want to add another? (y/n): ");
            fgets(choice, sizeof(choice), stdin);
            continue; // Skip to the next iteration of the do-while loop
        }

        printf("Enter Category (Material/Component): ");
        fgets(newItem.category, sizeof(newItem.category), stdin);
        newItem.category[strcspn(newItem.category, "\n")] = '\0';
        if (newItem.supplier[0] == '\0') strcpy(newItem.supplier, " ");

        printf("Enter Specification: ");
        fgets(newItem.specification, sizeof(newItem.specification), stdin);
        newItem.specification[strcspn(newItem.specification, "\n")] = '\0';
        if (newItem.supplier[0] == '\0') strcpy(newItem.supplier, " ");

        printf("Enter Qty: ");
        if (fgets(buffer, sizeof(buffer), stdin))
        {
            sscanf(buffer, "%d", &newItem.qty);
        }

        printf("Enter MinStock: ");
        if (fgets(buffer, sizeof(buffer), stdin))
        {
            sscanf(buffer, "%d", &newItem.minStock);
        }

        printf("Enter Unit Price: ");
        if (fgets(buffer, sizeof(buffer), stdin))
        {
            sscanf(buffer, "%f", &newItem.unitPrice);
        }

        printf("Enter Supplier: ");
        fgets(newItem.supplier, sizeof(newItem.supplier), stdin);
        newItem.supplier[strcspn(newItem.supplier, "\n")] = '\0';
        if (newItem.supplier[0] == '\0') strcpy(newItem.supplier, " ");

        /*saved the counter for the material and component id in a seperate txt file in order
        to make sure for the uniqness of the count number*/

        int lastMaterialId = 0, lastComponentId = 0;

        FILE *counterFp = fopen("id_counter.txt", "r");
        if (counterFp)
        {
            fscanf(counterFp, "Material:%d\nComponent:%d", &lastMaterialId, &lastComponentId);
            fclose(counterFp);
        }

        // Maintenance count is always 0 for new items
        newItem.maintenanceCount = 0;
        


        if (strcmp(newItem.category, "Material") == 0)
        {
            lastMaterialId++;
            sprintf(newItem.id, "MT%03d", lastMaterialId);
        }
        else if (strcmp(newItem.category, "Component") == 0)
        {
            lastComponentId++;
            sprintf(newItem.id, "CP%03d", lastComponentId);
        }
        else
        {
            strcpy(newItem.id, "UN000"); // Default for unknown categories
        }

        // Save updated counters back
        counterFp = fopen("id_counter.txt", "w");
        if (counterFp)
        {
            fprintf(counterFp, "Material:%d\nComponent:%d", lastMaterialId, lastComponentId);
            fclose(counterFp);
        }

        struct Node *newNode = malloc(sizeof(struct Node));
        if (!newNode)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }
        newNode->item = newItem;
        newNode->next = NULL;

        if (!head)
            head = tail = newNode;
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        FILE *fp = fopen("components_materials.txt", "w");
        if (!fp)
        {
            printf("Could not open file for writing.\n");
            return 1;
        }

        /* save the data into the data txt file*/
        struct Node *curr = head;
        while (curr)
        {
            char lineBuffer[512];
            sprintf(lineBuffer, "%s,%s,%s,%s,%d,%d,%.2f,%s,%d\n",
                    curr->item.id, curr->item.name, curr->item.category,
                    curr->item.specification, curr->item.qty, curr->item.minStock,
                    curr->item.unitPrice, curr->item.supplier, curr->item.maintenanceCount);
            fputs(lineBuffer, fp);
            curr = curr->next;
        }
        fclose(fp);

        while (head)
        {
            struct Node *tmp = head;
            head = head->next;
            free(tmp);
        }

        printf("Record added successfully! ID: %s\n", newItem.id);
        printf("Do you want to add another? (y/n): ");
        fgets(choice, sizeof(choice), stdin);

    } while (choice[0] == 'y' || choice[0] == 'Y');
    return 0;
}

//=================================================================================================================

/* menu for the whole component and material system. if this is the first time opening up the system then it would make sure it create a new txt file*/
void component_menu(void) {
    int count = 0;
    struct data *records = getall(&count);

    if (count == 0) {
        printf("\n\n--- Stock Alert ---\n");
        printf("No records found in the system or file is empty.\n");
    } else {
        printf("\n\n--- Stock Alert ---\n");
        int alertFound = 0;
        for (int i = 0; i < count; i++) {
            if (records[i].qty < records[i].minStock) {
                printf("Item %s (%s) is below minimum stock. Current: %d, Minimum: %d\n",
                       records[i].id, records[i].name, records[i].qty, records[i].minStock);
                alertFound = 1;
            }
        }
        if (!alertFound) {
            printf("All items are above minimum stock level.\n");
        }
        printf("-------------------\n");
    }

    if (records) {
        free(records);
    }

    int choice;
    do {
        printf("\n--- Inventory Management System ---\n");
        printf("1. Add New Item\n");
        printf("2. Search for an Item\n");
        printf("3. Edit an Item\n");
        printf("4. Delete an Item\n");
        printf("5. View All Items\n");
        printf("6. Exit\n");
        printf("-----------------------------------\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        // No clearInputBuffer() here - it's handled in interface.c
        while (getchar() != '\n');

        switch (choice) {
        case 1: addItem(); break;
        case 2: search(); break;
        case 3: edit(); break;
        case 4: {
            char identifierToDelete[50];
            printf("\nEnter the ID or Name of the item to delete: ");
            scanf("%s", identifierToDelete); // Use scanf instead of fgets
            deleteItem(identifierToDelete);
            break;
        }
        case 5: printAll(); break;
        case 6: printf("Exiting system. Goodbye!\n"); break;
        default: printf("Invalid choice. Please try again.\n"); break;
        }
    } while (choice != 6);
}
