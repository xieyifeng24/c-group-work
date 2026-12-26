#include <stdio.h>
#include <string.h>
#include <time.h>
#include "system.h"
int readTransaction(FILE *fp,struct Transaction *row){
    char comma;
    fscanf(fp," ");
    if(feof(fp))return 0;
    if(!readField(fp,row->id,19,','))return -1;
    if(!readField(fp,row->date,19,',') || !validDate(row->date))return -1;
    if(!readField(fp,row->time,19,',') || !validTime(row->time))return -1;
    if(!readField(fp,row->cashierid,19,','))return -1;
    if(fscanf(fp,"%2d%c",&row->counter,&comma)!=2 || comma!=',')return -1;
    if(!readField(fp,row->code,9,','))return -1;
    if(fscanf(fp,"%d,%d",&row->quantity,&row->price)!=2)return -1;
    if(row->counter<1 || row->quantity<1 || row->price<0)return -1;
    return 1;
}
void viewReceipt(char cashierid[],int counter){
    char id[20],filename[60]="receipts/";
    struct Transaction row;
    printf("Receipt ID (e.g. T0001): ");
    if(scanf("%19s",id)!=1)return;
    if(id[0]=='t')id[0]='T';
    if(id[0]!='T' || strlen(id)<5){
        printf("Invalid receipt ID.\n");
        return;
    }
    for(int i=1;id[i]!='\0';i++){
        if(id[i]<'0'||id[i]>'9'){
            printf("Invalid receipt ID.\n");
            return;
        }
    }
    int found=0;
    FILE *fp=fopen("transactions.txt","r");
    if(fp!=NULL){
        while(readTransaction(fp,&row)==1){
            if(strcmp(row.id,id)==0 && row.counter==counter && strcmp(row.cashierid,cashierid)==0){
                found=1;
                break;
            }
        }
        fclose(fp);
    }
    if(!found){
        printf("Receipt not found for this cashier.\n");
        return;
    }
    strcat(filename,id);
    strcat(filename,".txt");
    fp=fopen(filename,"r");
    if(fp==NULL){
        printf("Cannot open %s.\n",filename);
        return;
    }
    int c;
    while((c=getc(fp))!=EOF)putchar(c);
    fclose(fp);
}
int getOrderNumber(void){
    FILE *fp=fopen("transactions.txt","r");
    int num,max=0,c;
    if(fp==NULL)return 1;
    while(fscanf(fp," T%9d",&num)==1){
        if(num>max)max=num;
        do{
            c=getc(fp);
        }while(c!='\n' && c!=EOF);
    }
    fclose(fp);
    return max+1;
}
int validDate(char date[]){
    int days[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(strlen(date)!=10 || date[4]!='-' || date[7]!='-')return 0;
    int year=0;
    for(int i=0;i<10;i++){
        if(i==4 || i==7)continue;
        if(date[i]<'0' || date[i]>'9')return 0;
        if(i<4)year=year*10+(date[i]-'0');
    }
    int month=(date[5]-'0')*10+(date[6]-'0');
    int day=(date[8]-'0')*10+(date[9]-'0');
    if(year==0 || month<1 || month>12)return 0;
    if(year%400==0 || (year%4==0 && year%100!=0))days[1]=29;
    if(day<1 || day>days[month-1])return 0;
    return 1;
}
int validTime(char text[]){
    if(strlen(text)!=5 || text[2]!=':')return 0;
    for(int i=0;i<5;i++){
        if(i==2)continue;
        if(text[i]<'0' || text[i]>'9')return 0;
    }
    int hour=(text[0]-'0')*10+(text[1]-'0');
    int minute=(text[3]-'0')*10+(text[4]-'0');
    if(hour>23 || minute>59)return 0;
    return 1;
}
void makeOrderID(int num,char id[]){
    int digits=4;
    for(int n=num;n>=10000;n=n/10)digits++;
    id[0]='T';
    id[digits+1]='\0';
    for(int i=digits;i>0;i--){
        id[i]='0'+num%10;
        num=num/10;
    }
}
int printReceipt(FILE *out,struct CartItem cart[],int count,struct Transaction order,char name[]){
    double total=0;
    if(fprintf(out,"=======================================\n"
                   "          FRESH FRUIT MARKET\n"
                   "=======================================\n"
                   "Receipt ID: %s\nDate: %s\nTime: %s\n"
                   "Cashier ID: %s\nCashier: %s\nCounter: %02d\n"
                   "---------------------------------------\n"
                   "%-12s %5s %8s %10s\n",order.id,order.date,order.time,
                   order.cashierid,name,order.counter,"Product","Qty","Price","Total")<0)return 0;
    for(int i=0;i<count;i++){
        if(fprintf(out,"%-12s %5d %8.2f %10.2f\n",cart[i].name,cart[i].quantity,
                   cart[i].price,cart[i].subtotal)<0)return 0;
        total+=cart[i].subtotal;
    }
    if(fprintf(out,"---------------------------------------\n"
                   "TOTAL: RM %.2f\n"
                   "=======================================\n"
                   "       Thank you for shopping!\n",total)<0)return 0;
    return 1;
}
int checkout(struct CartItem cart[],int cartCount,char cashierid[],char name[],int counter){
    struct Transaction order={0};
    char filename[60];
    FILE *receipt;
    if(cartCount<=0)return 0;
    time_t now=time(NULL);
    if(now==(time_t)-1){
        printf("Cannot read system time.\n");
        return 0;
    }
    struct tm *local=localtime(&now);
    if(local==NULL || strftime(order.date,sizeof order.date,"%Y-%m-%d",local)==0 ||
       strftime(order.time,sizeof order.time,"%H:%M",local)==0){
        printf("Cannot get local date and time.\n");
        return 0;
    }
    strcpy(order.cashierid,cashierid);
    order.counter=counter;
    int num=getOrderNumber();
    do{
        makeOrderID(num,order.id);
        strcpy(filename,"receipts/");
        strcat(filename,order.id);
        strcat(filename,".txt");
        receipt=fopen(filename,"r");
        if(receipt==NULL)break;
        fclose(receipt);
        num++;
    }while(1);
    FILE *fp=fopen("transactions.txt","a");
    if(fp==NULL){
        printf("Cannot open transactions.txt!\n");
        return 0;
    }
    receipt=fopen(filename,"a");
    if(receipt==NULL){
        fclose(fp);
        printf("Cannot create receipt. Check the receipts folder.\n");
        return 0;
    }
    int saved=printReceipt(receipt,cart,cartCount,order,name);
    if(fclose(receipt)!=0 || !saved){
        fclose(fp);
        printf("Cannot save receipt. Check %s.\n",filename);
        return 0;
    }
    for(int i=0;i<cartCount;i++){
        int price=(int)(cart[i].price*100+0.5);
        if(fprintf(fp,"%s,%s,%s,%s,%02d,%s,%d,%d\n",order.id,order.date,order.time,
                   cashierid,counter,cart[i].code,cart[i].quantity,price)<0){
            saved=0;
            break;
        }
    }
    if(fclose(fp)!=0 || !saved){
        printf("Check transactions.txt and %s before retrying.\n",filename);
        return 0;
    }
    printReceipt(stdout,cart,cartCount,order,name);
    printf("Transaction completed!\n");
    return 1;
}
