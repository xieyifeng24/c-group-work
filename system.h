#include <stdio.h>
struct Product {
    char code[10];
    char name[30];
    double price;
};
struct CartItem {
    char code[10];
    char name[30];
    double price;
    int quantity;
    double subtotal;
};
struct Transaction{
    char id[20];
    char date[20];
    char time[20];
    char cashierid[20];
    int counter;
    char code[10];
    int quantity;
    int price;
};
int readField(FILE *fp, char text[], int limit, char end);
void shoppingSystem(char cashierid[], char name[], int counter);
int checkout(struct CartItem cart[], int cartCount, char cashierid[], char name[], int counter);
int readTransaction(FILE *fp,struct Transaction *row);
int loadProducts(struct Product products[]);
int searchProduct(struct Product products[],int count,char code[]);
int validDate(char date[]);
int validTime(char text[]);
void viewReceipt(char cashierid[],int counter);
