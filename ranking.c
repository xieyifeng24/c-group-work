#include <string.h>
#include "system.h"

struct MonthlyProduct {
    int year, month;
    char code[10];
    long quantity;
    float sales;
};

struct ReceiptTotal {
    struct Transaction first;
    long quantity;
    float amount;
};

struct ReceiptTotal receipts[5000];

void sortMonthlyProducts(struct MonthlyProduct list[], int count) {
    int i, j;
    struct MonthlyProduct temp;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            int swap = 0;

            if (list[j].year > list[i].year)
                swap = 1;
            else if (list[j].year == list[i].year && list[j].month > list[i].month)
                swap = 1;
            else if (list[j].year == list[i].year && list[j].month == list[i].month && list[j].quantity > list[i].quantity)
                swap = 1;

            if (swap == 1) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

void bestSellingProducts(void) {
    struct MonthlyProduct list[1000];
    struct Product products[100];
    struct Transaction row;
    int count = 0, i, found, position = 0, rank = 0;
    int year = 0, month = 0, productCount;
    FILE *fp = fopen("transactions.txt", "r");

    if (fp == NULL) {
        printf("Cannot open transactions.txt.\n");
        return;
    }

    while (readTransaction(fp, &row) == 1) {
        found = -1;

        for (i = 0; i < count; i++) {
            if (list[i].year == row.year && list[i].month == row.month && strcmp(list[i].code, row.code) == 0) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            found = count;
            list[found].year = row.year;
            list[found].month = row.month;
            strcpy(list[found].code, row.code);
            list[found].quantity = 0;
            list[found].sales = 0;
            count++;
        }

        list[found].quantity += row.quantity;
        list[found].sales += row.price * row.quantity;
    }

    fclose(fp);

    if (count == 0) {
        printf("No transactions found.\n");
        return;
    }

    productCount = loadProducts(products);
    sortMonthlyProducts(list, count);

    for (i = 0; i < count; i++) {
        int index;
        char name[30] = "Unknown";

        if (list[i].year != year || list[i].month != month) {
            year = list[i].year;
            month = list[i].month;
            printf("\n========== BEST SELLING PRODUCTS %04d-%02d ==========\n", year, month);
            printf("%-5s %-12s %-29s %13s %s\n", "Rank", "Product Code", "Product Name", "Quantity Sold", "Total Sales");
            position = 1;
            rank = 1;
        } else {
            position++;
            if (list[i].quantity != list[i - 1].quantity)
                rank = position;
        }

        index = searchProduct(products, productCount, list[i].code);
        if (index >= 0)
            strcpy(name, products[index].name);

        printf("%-5d %-12s %-29s %13ld RM %.2f\n", rank, list[i].code, name, list[i].quantity, list[i].sales);
    }
}

void transactionReportByCounter(void) {
    struct Transaction row;
    int counter, count = 0, i, found;
    long quantity = 0;
    float sales = 0;
    FILE *fp;

    while (1) {
        int ok, ch;

        printf("Enter counter number (01-99): ");
        ok = (scanf("%d", &counter) == 1);
        ch = getchar();

        if (ok && (ch == '\n' || ch == EOF) && counter >= 1 && counter <= 99)
            break;

        while (ch != '\n' && ch != EOF)
            ch = getchar();

        printf("Invalid input. Please try again.\n");
    }

    fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        printf("Cannot open transactions.txt.\n");
        return;
    }

    while (readTransaction(fp, &row) == 1) {
        if (row.counter != counter)
            continue;

        found = -1;

        for (i = 0; i < count; i++) {
            if (receipts[i].first.number == row.number) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            found = count;
            receipts[found].first = row;
            receipts[found].quantity = 0;
            receipts[found].amount = 0;
            count++;
        }

        receipts[found].quantity += row.quantity;
        receipts[found].amount += row.price * row.quantity;
        quantity += row.quantity;
        sales += row.price * row.quantity;
    }

    fclose(fp);

    if (count == 0) {
        printf("No transactions for counter %02d.\n", counter);
        return;
    }

    printf("\n========== TRANSACTION REPORT BY COUNTER %02d ==========\n", counter);
    printf("%-10s %-10s %-5s %-10s %14s %14s %s\n", "Receipt ID", "Date", "Time", "Cashier ID", "Counter Number", "Total Quantity", "Total Amount");

    for (i = 0; i < count; i++) {
        row = receipts[i].first;
        printf("T%04d      %04d-%02d-%02d %02d:%02d %-10s %14.2d %14ld RM %.2f\n", row.number, row.year, row.month, row.day, row.hour, row.minute, row.cashierid, row.counter, receipts[i].quantity, receipts[i].amount);
    }

    printf("Total Transactions: %d\n", count);
    printf("Total Quantity: %ld\n", quantity);
    printf("Total Sales: RM %.2f\n", sales);
}
