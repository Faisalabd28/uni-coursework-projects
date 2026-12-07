#ifndef INTERFACE_H
#define INTERFACE_H

#include <stdio.h>
#include "checkout.h"

#define MAX_LINE 256



void equipment_menu(void);
void component_menu(void);
void checkout_menu(void);
void mainMenu(void);

int load_all(BorrowRecord* out, int maxCount);

int generateNormalReport(void);
int generateMaintenanceReport(void);

#endif /* INTERFACE_H */