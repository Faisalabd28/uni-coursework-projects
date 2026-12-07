#ifndef INVENTORY_H
#define INVENTORY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct data
{
    char id[20];
    char name[50];
    char category[50];
    char specification[100];
    int qty;
    int minStock;
    float unitPrice;
    char supplier[50];
    int maintenanceCount;
};

struct data searchitem(const char *searchName);
int search();
int edit();
struct data *getall(int *count);
void printAll();
int deleteItem(const char *targetId);
int addItem();

#endif