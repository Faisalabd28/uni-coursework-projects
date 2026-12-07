#ifndef CHECKOUT_H
#define CHECKOUT_H

typedef struct
{
    char transactionID[16];
    char itemID[16];
    char borrower[64];
    int quantity;
    float totalCost;
    char borrowDate[11];
    char dueDate[11];
    char returnDate[11];
    char status[12];
    float penalty;
    char condition[8];
} BorrowRecord;

// --- MACROS AND CONSTANTS ---
#define BORROW_FILE "borrowing.txt"
#define EQUIP_FILE "equipment.txt"
#define COMP_FILE "components_materials.txt"
#define ID_LEN 16
#define NAME_LEN 64
#define DATE_LEN 11
#define STATUS_LEN 12
#define COND_LEN 8
#define ST_ONGOING "Ongoing"
#define ST_RETURNED "Returned"
#define ST_OVERDUE "Overdue"
#define ST_USED "Used"
#define MAX_RECORDS 500

// --- FUNCTION PROTOTYPES ---
int load_all(BorrowRecord arr[], int max);
int rewrite_all(const BorrowRecord arr[], int n);
int append_record(const BorrowRecord *r);
void generate_tid(char out[ID_LEN]);
int recordBorrowing(void);
int recordReturn(void);
void recordMaterialUsage(void);
void viewOngoing(void);
void markOverdue(void);
int updateStock(const char *itemID, int change, const char *condition);
int getItemStock(const char *itemID);
float getItemPrice(const char *itemID);
void checkout_menu(void);
int load_all(BorrowRecord arr[], int max);

#endif