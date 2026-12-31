#include <string.h>
#include <time.h>
#include "system.h"
int monthDays(int year,int month){
    int days[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(month==2){
        if((year%4==0&&year%100!=0)||year%400==0)return 29;
        else return 28;
    }
    return days[month-1];
}
int readTransaction(FILE *fp,struct Transaction *row){
    if(fscanf(fp," T%d,%d-%d-%d,%d:%d,%[^,],%d,%[^,],%d,%f",&row->number,&row->year,&row->month,&row->day,&row->hour,&row->minute,row->cashierid,&row->counter,row->code,&row->quantity,&row->price)==11){
        return 1;
    }
    return 0;
}
int nextOrder(void){
    FILE *fp=fopen("transactions.txt","r");
    struct Transaction row;
    int max=0;
    if(fp==NULL)return 1;
    while(readTransaction(fp,&row)==1){
        if(row.number>max)max=row.number;
    }
    fclose(fp);
    return max+1;
}
int checkout(struct CartItem cart[],int cartCount,char cashierid[],char name[],int counter){
    int i,num;
    float total=0;
    FILE *fp;
    time_t now;
    struct tm *today;
    if(cartCount<=0)return 0;
    now=time(NULL);
    today=localtime(&now);
    num=nextOrder();
    fp=fopen("transactions.txt","a");
    if(fp==NULL){
        printf("Cannot open transactions.txt.\n");
        return 0;
    }
    for(i=0;i<cartCount;i++){
        fprintf(fp,"T%04d,%04d-%02d-%02d,%02d:%02d,%s,%02d,%s,%d,%.2f\n",num,today->tm_year+1900,today->tm_mon+1,today->tm_mday,today->tm_hour,today->tm_min,cashierid,counter,cart[i].code,cart[i].quantity,cart[i].price);
    }
    fclose(fp);
    printf("\n=======================================\n");
    printf("          FRESH FRUIT MARKET\n");
    printf("=======================================\n");
    printf("Order ID: T%04d\n",num);
    printf("Date: %04d-%02d-%02d  Time: %02d:%02d\n",today->tm_year+1900,today->tm_mon+1,today->tm_mday,today->tm_hour,today->tm_min);
    printf("Cashier: %s (%s)  Counter: %02d\n",name,cashierid,counter);
    printf("---------------------------------------\n");
    printf("%-12s %5s %8s %10s\n","Product","Qty","Price","Total");
    for(i=0;i<cartCount;i++){
        float amount=cart[i].price*cart[i].quantity;
        printf("%-12s %5d %8.2f %10.2f\n",cart[i].name,cart[i].quantity,cart[i].price,amount);
        total+=amount;
    }
    printf("---------------------------------------\n");
    printf("TOTAL: RM %.2f\n",total);
    printf("=======================================\n");
    printf("Transaction completed!\n");
    return 1;
}