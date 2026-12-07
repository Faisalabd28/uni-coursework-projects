// equipment.h

#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// --- Constants ---
#define MAX_EQUIPMENT 100
#define ID_LENGTH 10
#define NAME_LENGTH 50
#define CATEGORY_LENGTH 30
#define SPEC_LENGTH 30
#define SUPPLIER_LENGTH 50

// --- Struct Definition ---
// This is the primary modification
typedef struct
{
    char id[ID_LENGTH];
    char name[NAME_LENGTH];
    char category[CATEGORY_LENGTH];
    char specification[SPEC_LENGTH];
    int qty;      // MODIFIED
    int minStock; // MODIFIED
    double cost;  // MODIFIED
    char supplier[SUPPLIER_LENGTH];
    int maintenance; // MODIFIED (0 for No, 1 for Yes)
} EquipmentItem;

// --- Function Prototypes ---
void addEquipment();
void displayEquipment();
void editEquipment();
void deleteEquipment();
void printAllEquipment();
void checkMaintenanceAlerts();
void equipment_menu(void);

#endif // EQUIPMENT_H