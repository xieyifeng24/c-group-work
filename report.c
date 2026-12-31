#include <string.h>
#include "system.h"

struct Summary {
    int date, orders;
    long items;
    float sales;
};

int monday(int year, int month, int day) {
    int years = year - 1;
    int leapYears = years / 4 - years / 100 + years / 400;
    int days = years * 365 + leapYears;
    int i;

    for (i = 1; i < month; i++) {
        days += monthDays(year, i);
    }

    days += day - 1;
    day -= days % 7;

    if (day < 1) {
        month--;
        if (month == 0) {
            month = 12;
            year--;
        }
        day += monthDays(year, month);
    }

    return year * 10000 + month * 100 + day;
}

void printPeriod(char type[], int date) {
    int year = date / 10000;
    int month = date / 100 % 100;
    int day = date % 100;

    if (strcmp(type, "Monthly") == 0) {
        printf("%04d-%02d                 ", year, month);
        return;
    }

    printf("%04d-%02d-%02d", year, month, day);

    if (strcmp(type, "Daily") == 0) {
        printf("              ");
        return;
    }

    day += 6;

    if (day > monthDays(year, month)) {
        day -= monthDays(year, month);
        month++;
        if (month == 13) {
            month = 1;
            year++;
        }
    }

    printf(" to %04d-%02d-%02d", year, month, day);
}

void sortSummaries(struct Summary list[], int count) {
    int i, j;
    struct Summary temp;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (list[j].date > list[i].date) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

void salesReport(char type[], char label[]) {
    struct Summary list[1000];
    int numbers[5000], dates[5000];
    int count = 0, orders = 0, i, j, found;
    struct Transaction row;
    FILE *fp;

    printf("\n%s Sales Report\n", type);

    fp = fopen("transactions.txt", "r");
    if (fp == NULL) {
        printf("Cannot open transactions.txt.\n");
        return;
    }

    while (readTransaction(fp, &row) == 1) {
        int date = row.year * 10000 + row.month * 100 + row.day;

        if (strcmp(type, "Monthly") == 0)
            date = row.year * 10000 + row.month * 100;
        if (strcmp(type, "Weekly") == 0)
            date = monday(row.year, row.month, row.day);

        found = -1;

        for (i = 0; i < count; i++) {
            if (list[i].date == date) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            found = count;
            list[found].date = date;
            list[found].orders = 0;
            list[found].items = 0;
            list[found].sales = 0;
            count++;
        }

        j = -1;

        for (i = 0; i < orders; i++) {
            if (numbers[i] == row.number && dates[i] == date) {
                j = i;
                break;
            }
        }

        if (j == -1) {
            numbers[orders] = row.number;
            dates[orders] = date;
            orders++;
            list[found].orders++;
        }

        list[found].items += row.quantity;
        list[found].sales += row.price * row.quantity;
    }

    fclose(fp);

    if (count == 0) {
        printf("No transactions found.\n");
        return;
    }

    sortSummaries(list, count);

    printf("%-24s %8s %9s   %s\n", label, "Orders", "Items", "Sales (RM)");

    for (i = 0; i < count; i++) {
        printPeriod(type, list[i].date);
        printf(" %8d %9ld   %.2f\n", list[i].orders, list[i].items, list[i].sales);
    }
}

void dailySalesReport(void) {
    salesReport("Daily", "Date");
}

void weeklySalesReport(void) {
    salesReport("Weekly", "Week (Mon to Sun)");
}

void monthlySalesReport(void) {
    salesReport("Monthly", "Month");
}
