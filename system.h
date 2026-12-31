#include <stdio.h>
struct Product{
    char code[10];
    char name[30];
    float price;
};
struct CartItem{
    char code[10];
    char name[30];
    float price;
    int quantity;
    float subtotal;
};
struct Transaction{
    int number;
    int year,month,day;
    int hour,minute;
    char cashierid[20];
    int counter;
    char code[10];
    int quantity;
    float price;
};
char readChoice(void);
void shoppingSystem(char cashierid[],char name[],int counter);
int checkout(struct CartItem cart[],int cartCount,char cashierid[],char name[],int counter);
int readTransaction(FILE *fp,struct Transaction *row);
int loadProducts(struct Product products[]);
int searchProduct(struct Product products[],int count,char code[]);
void dailySalesReport(void);
void weeklySalesReport(void);
void monthlySalesReport(void);
void bestSellingProducts(void);
void transactionReportByCounter(void);
int monthDays(int year,int month);
int nextOrder(void);