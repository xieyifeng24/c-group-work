#include<stdio.h>
struct Cart
{
    char code[10];
    char name[30];
    double price;
    int quantity;
    double subtotal;
};

int main()
{
FIlE *fptr = fopen("product.txt","r");
fscanf(fp, "%s %s %lf", code, name, &price);
printf("%s\t%s\t%lf",code,name,price);
fclose(fptr)

}