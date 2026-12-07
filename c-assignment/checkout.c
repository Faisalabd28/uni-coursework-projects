#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "checkout.h"

int load_all(BorrowRecord arr[], int max)
{
    FILE *fp = fopen(BORROW_FILE, "r");
    if (!fp)
        return 0;

    char line[512];
    int count = 0;

    // Skip header
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return 0;
    }

    // Read each line safely
    while (count < max && fgets(line, sizeof(line), fp))
    {
        // Remove trailing newline
        line[strcspn(line, "\r\n")] = 0;

        // Try to parse 11 fields
        if (sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%f,%[^,],%d,%f",
                   arr[count].transactionID,
                   arr[count].itemID,
                   arr[count].borrower,
                   arr[count].borrowDate,
                   arr[count].dueDate,
                   arr[count].returnDate,
                   arr[count].status,
                   &arr[count].penalty,
                   arr[count].condition,
                   &arr[count].quantity,
                   &arr[count].totalCost) == 11)
        {
            count++;
        }
        else
        {
            printf("DEBUG: Skipped malformed line -> %s\n", line);
        }
    }

    fclose(fp);
    return count;
}

int rewrite_all(const BorrowRecord arr[], int n)
{
    FILE *fp = fopen(BORROW_FILE, "w");
    if (!fp)
        return 0;

    fprintf(fp, "TID,ItemID,Borrower,BorrowDate,DueDate,ReturnDate,Status,Penalty,Condition,Quantity,TotalCost\n");
    for (int i = 0; i < n; i++)
    {
        fprintf(fp, "%s,%s,%s,%s,%s,%s,%s,%.2f,%s,%d,%.2f\n", arr[i].transactionID, arr[i].itemID, arr[i].borrower, arr[i].borrowDate, arr[i].dueDate, arr[i].returnDate, arr[i].status, arr[i].penalty, arr[i].condition, arr[i].quantity, arr[i].totalCost);
    }

    fclose(fp);
    return 1;
}

int append_record(const BorrowRecord *r)
{
    FILE *fp = fopen(BORROW_FILE, "a");
    if (!fp)
        return 0;
    fprintf(fp, "%s,%s,%s,%s,%s,%s,%s,%.2f,%s,%d,%.2f\n", r->transactionID, r->itemID, r->borrower, r->borrowDate, r->dueDate, r->returnDate, r->status, r->penalty, r->condition, r->quantity, r->totalCost);
    fclose(fp);
    return 1;
}

void generate_tid(char out[ID_LEN])
{
    BorrowRecord arr[MAX_RECORDS];
    int n = load_all(arr, MAX_RECORDS);
    if (n == 0)
    {
        strcpy(out, "T001");
        return;
    }
    int maxID = 0;
    for (int i = 0; i < n; i++)
    {
        int idNum = atoi(arr[i].transactionID + 1);
        if (idNum > maxID)
            maxID = idNum;
    }
    sprintf(out, "T%03d", maxID + 1);
}

// --- CORE LOGIC FUNCTIONS ---
int recordBorrowing(void)
{
    BorrowRecord rec;
    char tid[ID_LEN];
    generate_tid(tid);
    strcpy(rec.transactionID, tid);

    printf("Enter Item ID (Equipment/Component): ");
    scanf("%s", rec.itemID);

    if (strncmp(rec.itemID, "MT", 2) == 0)
    {
        printf("\n❌ Error: Materials (MTxxx) cannot be borrowed.\n   Please use the 'Record Material Usage' option instead.\n");
        return 0;
    }

    int borrowQty = 0;
    printf("Enter quantity to borrow: ");
    scanf("%d", &borrowQty);

    if (borrowQty <= 0)
    {
        printf("❌ Error: Invalid quantity.\n");
        return 0;
    }

    int availableStock = getItemStock(rec.itemID);
    if (availableStock == -1)
    {
        printf("❌ Error: Item ID '%s' not found in inventory.\n", rec.itemID);
        return 0;
    }
    if (borrowQty > availableStock)
    {
        printf("❌ Cannot borrow %d items, only %d are available in stock.\n", borrowQty, availableStock);
        return 0;
    }

    printf("Enter Borrower Name: ");
    scanf(" %[^\n]", rec.borrower);
    printf("Enter Borrow Date (dd/mm/yyyy): ");
    scanf("%s", rec.borrowDate);
    printf("Enter Due Date (dd/mm/yyyy): ");
    scanf("%s", rec.dueDate);

    strcpy(rec.returnDate, "-");
    strcpy(rec.status, ST_ONGOING);
    rec.penalty = 0.0;
    strcpy(rec.condition, "Good");
    rec.quantity = borrowQty;

    float price = getItemPrice(rec.itemID);
    float totalCost = price * borrowQty;
    printf("ℹ Total cost for this transaction: %.2f\n", totalCost);
    rec.totalCost = totalCost;

    if (!updateStock(rec.itemID, -borrowQty, NULL))
    {
        printf("❌ Error updating stock file.\n");
        return 0;
    }

    if (append_record(&rec))
    {
        printf("✅ Borrowing recorded successfully with Transaction ID: %s\n", rec.transactionID);
        return 1;
    }
    else
    {
        printf("❌ Failed to write to borrowing file.\n");
        updateStock(rec.itemID, +borrowQty, NULL);
        return 0;
    }
}

int recordReturn(void)
{
    BorrowRecord arr[MAX_RECORDS];
    int n = load_all(arr, MAX_RECORDS);
    if (n == 0)
    {
        printf("No borrowings found.\n");
        return 0;
    }

    char tid[ID_LEN];
    printf("Enter Transaction ID to return: ");
    scanf("%s", tid);

    int i, found = -1;
    for (i = 0; i < n; i++)
    {
        if (strcmp(arr[i].transactionID, tid) == 0)
        {
            if (strcmp(arr[i].status, ST_RETURNED) == 0 || strcmp(arr[i].status, ST_USED) == 0)
            {
                printf("❌ Error: This transaction is already closed.\n");
                return 0;
            }
            found = i;
            break;
        }
    }
    if (found == -1)
    {
        printf("❌ Transaction ID not found.\n");
        return 0;
    }

    printf("Enter Return Date (dd/mm/yyyy): ");
    scanf("%s", arr[found].returnDate);
    printf("Enter Condition (Good/Poor): ");
    scanf("%s", arr[found].condition);

    int d, m, y, rd, rm, ry;
    sscanf(arr[found].dueDate, "%d/%d/%d", &d, &m, &y);
    sscanf(arr[found].returnDate, "%d/%d/%d", &rd, &rm, &ry);
    int dueDays = d + m * 30 + y * 365, retDays = rd + rm * 30 + ry * 365;

    if (retDays > dueDays)
    {
        arr[found].penalty = (retDays - dueDays) * 1.5;
        strcpy(arr[found].status, ST_OVERDUE);
    }
    else
    {
        arr[found].penalty = 0;
        strcpy(arr[found].status, ST_RETURNED);
    }

    updateStock(arr[found].itemID, +arr[found].quantity, arr[found].condition);

    rewrite_all(arr, n);
    printf("✅ Return of %d item(s) recorded successfully.\n", arr[found].quantity);
    return 1;
}

void recordMaterialUsage(void)
{
    BorrowRecord rec;
    char tid[ID_LEN];
    generate_tid(tid);
    strcpy(rec.transactionID, tid);

    char itemID[ID_LEN];
    printf("Enter Material ID to use (e.g., MT001): ");
    scanf("%s", itemID);

    if (strncmp(itemID, "MT", 2) != 0)
    {
        printf("❌ Error: This function is for materials (MTxxx) only.\n");
        return;
    }

    int qty;
    printf("Enter quantity to use: ");
    scanf("%d", &qty);
    if (qty <= 0)
    {
        printf("❌ Error: Invalid quantity.\n");
        return;
    }

    int availableStock = getItemStock(itemID);
    if (availableStock == -1)
    {
        printf("❌ Error: Material ID '%s' not found.\n", itemID);
        return;
    }
    if (qty > availableStock)
    {
        printf("❌ Not enough stock. Only %d available.\n", availableStock);
        return;
    }

    printf("Enter User Name: ");
    scanf(" %[^\n]", rec.borrower);

    float price = getItemPrice(itemID);
    float totalCost = price * qty;
    printf("ℹ Total cost for this usage: %.2f\n", totalCost);

    updateStock(itemID, -qty, NULL);

    strcpy(rec.itemID, itemID);
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(rec.borrowDate, sizeof(rec.borrowDate), "%d/%m/%Y", tm);

    strcpy(rec.dueDate, "N/A");
    strcpy(rec.returnDate, "N/A");
    strcpy(rec.status, ST_USED);
    rec.penalty = 0.0;
    strcpy(rec.condition, "N/A");
    rec.quantity = qty;
    rec.totalCost = totalCost;

    append_record(&rec);
    printf("✅ Logged usage successfully with Transaction ID: %s.\n", rec.transactionID);
}

void viewOngoing(void)
{
    BorrowRecord arr[MAX_RECORDS];
    int n = load_all(arr, MAX_RECORDS);

    if (n == 0)
    {
        printf("No borrowings found.\n");
        return;
    }

    printf("\n%-10s | %-10s | %-5s | %-20s | %-12s | %-12s\n", "TID", "Item ID", "Qty", "Borrower", "Borrowed", "Due");
    printf("--------------------------------------------------------------------------------\n");
    int ongoing_count = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(arr[i].status, ST_ONGOING) == 0)
        {
            printf("%-10s | %-10s | %-5d | %-20s | %-12s | %-12s\n", arr[i].transactionID, arr[i].itemID, arr[i].quantity, arr[i].borrower, arr[i].borrowDate, arr[i].dueDate);
            ongoing_count++;
        }
    }
    if (ongoing_count == 0)
    {
        printf("No ongoing borrowings found.\n");
    }
}

void markOverdue(void)
{
    BorrowRecord arr[MAX_RECORDS];
    int n = load_all(arr, MAX_RECORDS);
    if (n == 0)
    {
        printf("No borrowings found.\n");
        return;
    }

    char today_str[DATE_LEN];
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(today_str, sizeof(today_str), "%d/%m/%Y", tm);
    printf("Today's Date is: %s. Checking for overdue items...\n", today_str);

    int td, tm_mon, ty;
    sscanf(today_str, "%d/%d/%d", &td, &tm_mon, &ty);
    long today_days = ty * 365 + tm_mon * 30 + td;

    int updated_count = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(arr[i].status, ST_ONGOING) == 0)
        {
            int d, m, y;
            sscanf(arr[i].dueDate, "%d/%d/%d", &d, &m, &y);
            long due_days = y * 365 + m * 30 + d;
            if (today_days > due_days)
            {
                strcpy(arr[i].status, ST_OVERDUE);
                arr[i].penalty = (today_days - due_days) * 1.5;
                updated_count++;
            }
        }
    }

    if (updated_count > 0)
    {
        rewrite_all(arr, n);
        printf("✅ Found and updated %d overdue item(s).\n", updated_count);
    }
    else
    {
        printf("✅ No new overdue items found.\n");
    }
}

// --- HELPER FUNCTIONS ---
static int updateEquipmentStock(const char *itemID, int change, const char *condition)
{
    FILE *fpIn = fopen(EQUIP_FILE, "r");
    if (!fpIn)
        return 0;

    char lines[MAX_RECORDS][512];
    int line_count = 0;

    while (line_count < MAX_RECORDS && fgets(lines[line_count], sizeof(lines[0]), fpIn))
    {
        lines[line_count][strcspn(lines[line_count], "\n")] = 0;
        line_count++;
    }
    fclose(fpIn);

    int updated = 0;
    for (int i = 0; i < line_count; i++)
    {
        char id[32], name[64], cat[64], spec[64], loc[64], status[32];
        int stock, maintenance;

        if (sscanf(lines[i], "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%d,%d",
                   id, name, cat, spec, loc, status, &stock, &maintenance) == 8)
        {

            if (strcmp(id, itemID) == 0)
            {
                if (condition != NULL && strcmp(condition, "Poor") == 0)
                {
                    maintenance += change;
                }
                else
                {
                    stock += change;
                }
                sprintf(lines[i], "%s,%s,%s,%s,%s,%s,%d,%d",
                        id, name, cat, spec, loc, status, stock, maintenance);
                updated = 1;
                break;
            }
        }
    }

    if (updated)
    {
        FILE *fpOut = fopen(EQUIP_FILE, "w");
        if (!fpOut)
            return 0;
        for (int i = 0; i < line_count; i++)
        {
            fprintf(fpOut, "%s\n", lines[i]);
        }
        fclose(fpOut);
    }

    return updated;
}

static int updateComponentStock(const char *itemID, int change, const char *condition)
{
    FILE *fpIn = fopen(COMP_FILE, "r");
    if (!fpIn)
        return 0;

    char lines[MAX_RECORDS][512];
    int line_count = 0;

    while (line_count < MAX_RECORDS && fgets(lines[line_count], sizeof(lines[0]), fpIn))
    {
        lines[line_count][strcspn(lines[line_count], "\n")] = 0;
        line_count++;
    }
    fclose(fpIn);

    int updated = 0;
    for (int i = 0; i < line_count; i++)
    {
        char id[32], name[64], cat[64], spec[64], sup[64];
        int stock, minStock, maintenance;
        float price;

        if (sscanf(lines[i], "%[^,],%[^,],%[^,],%[^,],%d,%d,%f,%[^,],%d",
                   id, name, cat, spec, &stock, &minStock, &price, sup, &maintenance) == 9)
        {

            if (strcmp(id, itemID) == 0)
            {
                if (condition != NULL && strcmp(condition, "Poor") == 0)
                {
                    maintenance += change;
                }
                else
                {
                    stock += change;
                }
                sprintf(lines[i], "%s,%s,%s,%s,%d,%d,%.2f,%s,%d",
                        id, name, cat, spec, stock, minStock, price, sup, maintenance);
                updated = 1;
                break;
            }
        }
    }

    if (updated)
    {
        FILE *fpOut = fopen(COMP_FILE, "w");
        if (!fpOut)
            return 0;
        for (int i = 0; i < line_count; i++)
        {
            fprintf(fpOut, "%s\n", lines[i]);
        }
        fclose(fpOut);
    }

    return updated;
}

int updateStock(const char *itemID, int change, const char *condition)
{
    if (strncmp(itemID, "MT", 2) == 0 || strncmp(itemID, "CP", 2) == 0)
    {
        return updateComponentStock(itemID, change, condition);
    }
    else
    {
        return updateEquipmentStock(itemID, change, condition);
    }
}

int getItemStock(const char *itemID)
{
    const char *filename = (strncmp(itemID, "MT", 2) == 0 || strncmp(itemID, "CP", 2) == 0) ? COMP_FILE : EQUIP_FILE;
    FILE *fp = fopen(filename, "r");
    if (!fp)
        return -1;

    char line[512];
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp))
    {
        char id[32];
        int stock = 0;
        if (strncmp(line, itemID, strlen(itemID)) == 0 && line[strlen(itemID)] == ',')
        {
            if (strcmp(filename, EQUIP_FILE) == 0)
            {
                // Skips the first 6 string fields, then reads the integer stock
                sscanf(line, "%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%d", &stock);
            }
            else
            {
                // Skips the first 4 string fields, then reads the integer stock
                sscanf(line, "%*[^,],%*[^,],%*[^,],%*[^,],%d", &stock);
            }
            fclose(fp);
            return stock;
        }
    }
    fclose(fp);
    return -1;
}

float getItemPrice(const char *itemID)
{
    if (strncmp(itemID, "CP", 2) != 0 && strncmp(itemID, "MT", 2) != 0)
    {
        return 0.0f;
    }

    FILE *fp = fopen(COMP_FILE, "r");
    if (!fp)
        return 0.0f;

    char line[512];
    fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp))
    {
        char id[32];
        float price = 0.0f;
        if (sscanf(line, "%[^,],%*[^,],%*[^,],%*[^,],%*d,%*d,%f", id, &price) == 2)
        {
            if (strcmp(id, itemID) == 0)
            {
                fclose(fp);
                return price;
            }
        }
    }
    fclose(fp);
    return 0.0f;
}

// --- MENU FUNCTION ---
void checkout_menu(void)
{
    int choice;
    while (1)
    {
        printf("\n--- Borrowing & Usage Management ---\n");
        printf("1. Record a new Borrowing (Equipment/Component)\n");
        printf("2. Record a Return\n");
        printf("3. Record Material Usage\n");
        printf("4. View Ongoing Borrowings\n");
        printf("5. Mark Overdue Items (Auto-check today)\n");
        printf("0. Back to Main Menu\n");
        printf("---------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
                ;
            choice = -1;
        }

        switch (choice)
        {
        case 1:
            recordBorrowing();
            break;
        case 2:
            recordReturn();
            break;
        case 3:
            recordMaterialUsage();
            break;
        case 4:
            viewOngoing();
            break;
        case 5:
            markOverdue();
            break;
        case 0:
            return;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
}