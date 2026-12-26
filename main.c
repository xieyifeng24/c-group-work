#include <stdio.h>
#include <string.h>
#include "system.h"

struct Staff{
    char id[20];
    char name[50];
    char password[32];
};
struct Cashier{
    char id[20];
    char name[50];
    char password[32];
    int counter;
};
struct Staff manager,assistants[100];
struct Cashier cashiers[99];
int hasManager=0;
int assistantCount=0;
int cashierCount=0;
int readField(FILE *fp, char text[], int limit, char end){
    int i=0;
    int c=getc(fp);
    while(c!=end && c!='\n' && c!='\r' && c!=EOF){
        if(i>=limit || c==',')return 0;
        text[i]=c;
        i++;
        c=getc(fp);
    }
    text[i]='\0';
    if(i==0)return 0;
    if(end==',' && c!=',')return 0;
    return 1;
}
int loadAccounts(char file[],struct Staff people[],int limit){
    FILE *fp=fopen(file,"r");
    int n=0;
    if(fp==NULL)return -1;
    while(1){
        fscanf(fp," ");
        if(feof(fp)){
            fclose(fp);
            return n;
        }
        if(n==limit)break;
        if(!readField(fp,people[n].id,19,','))break;
        if(!readField(fp,people[n].name,49,','))break;
        if(!readField(fp,people[n].password,31,'\n'))break;
        n++;
    }
    fclose(fp);
    return -1;
}
int counterUsed(int counter);
int loadCashiers(void){
    FILE *fp=fopen("cashiers.txt","r");
    struct Cashier person;
    cashierCount=0;
    if(fp==NULL)return 0;
    while(1){
        fscanf(fp," ");
        if(feof(fp)){
            fclose(fp);
            return 1;
        }
        if(cashierCount==99)break;
        if(!readField(fp,person.id,19,','))break;
        if(!readField(fp,person.name,49,','))break;
        if(!readField(fp,person.password,31,','))break;
        if(fscanf(fp,"%2d",&person.counter)!=1)break;
        if(person.counter<1||person.counter>99||counterUsed(person.counter))break;
        cashiers[cashierCount]=person;
        cashierCount++;
    }
    fclose(fp);
    return 0;
}
int loadStaff(void){
    hasManager=loadAccounts("manager.txt",&manager,1);
    if(hasManager<0){
        printf("Check manager.txt.\n");
        return 0;
    }
    assistantCount=loadAccounts("assistants.txt",assistants,100);
    if(assistantCount<0){
        printf("Check assistants.txt.\n");
        return 0;
    }
    if(loadCashiers()==0){
        printf("Check cashiers.txt.\n");
        return 0;
    }
    return 1;
}
int idUsed(char id[]){
    if(hasManager==1){
        if(strcmp(manager.id,id)==0)return 1;
    }
    for(int i=0;i<assistantCount;i++){
        if(strcmp(assistants[i].id,id)==0)return 1;
    }
    for(int i=0;i<cashierCount;i++){
        if(strcmp(cashiers[i].id,id)==0)return 1;
    }
    return 0;
}
int counterUsed(int counter){
    for(int i=0;i<cashierCount;i++){
        if(cashiers[i].counter==counter)return 1;
    }
    return 0;
}
int hasComma(char text[]){
    for(int i=0;text[i]!='\0';i++){
        if(text[i]==',')return 1;
    }
    return 0;
}
int inputStaffInfo(char role[], char id[], char name[], char password[]){
    char input[100];
    int result;
    while(1){
        printf("%s ID: ",role);
        result=scanf("%99s",input);
        if(result!=1)return 0;
        if(strlen(input)>19||hasComma(input)){
            printf("Invalid %s ID. The ID exceeds 19 bytes or contains a comma (,).\n",role);
            continue;
        }
        strcpy(id,input);
        if(idUsed(id)==0)break;
        printf("This ID is already in use.\n");
    }
    printf("%s Name: ",role);
    int i=0;
    char c;
    if(scanf(" %c",&c)!=1)return 0;
    while(c!='\n' && c!='\r'){
        if(i<99)input[i++]=c;
        if(scanf("%c",&c)!=1)break;
    }
    input[i]='\0';
    if(i>49||hasComma(input)){
        printf("Invalid name. The name exceeds 49 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(name,input);
    printf("%s Password: ",role);
    result=scanf("%99s",input);
    if(result!=1)return 0;
    if(strlen(input)>31||hasComma(input)){
        printf("Invalid password. The password exceeds 31 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(password,input);
    return 1;
}
int saveAccount(char file[], struct Staff person){
    FILE *fp=fopen(file,"a");
    if(fp==NULL){
        printf("Cannot open %s.\n",file);
        return 0;
    }
    int saved=fprintf(fp,"%s,%s,%s\n",person.id,person.name,person.password);
    int closed=fclose(fp);
    if(saved<0||closed!=0)return 0;
    return 1;
}
int registerManager(void){
    struct Staff person;
    printf("\n=========== REGISTER MANAGER ===========\n");
    if(!inputStaffInfo("Manager",person.id,person.name,person.password))return 0;
    if(!saveAccount("manager.txt",person)){
        printf("Cannot save Manager.\n");
        return 0;
    }
    manager=person;
    hasManager=1;
    printf("Manager registered successfully.\n");
    return 1;
}
int registerAssistant(void){
    struct Staff person;
    if(assistantCount==100){
        printf("Assistant manager list is full.\n");
        return 0;
    }
    printf("\n====== REGISTER ASSISTANT MANAGER ======\n");
    if(!inputStaffInfo("Assistant Manager",person.id,person.name,person.password))return 0;
    if(!saveAccount("assistants.txt",person)){
        printf("Cannot save Assistant Manager.\n");
        return 0;
    }
    assistants[assistantCount]=person;
    assistantCount++;
    printf("Assistant Manager registered successfully.\n");
    return 1;
}
int registerCashier(void){
    struct Cashier person;
    FILE*fp;
    int result;
    int saved,closed;
    if(cashierCount==99){
        printf("All 99 cashiers are registered.\n");
        return 0;
    }
    printf("\n=========== REGISTER CASHIER ===========\n");
    if(!inputStaffInfo("Cashier",person.id,person.name,person.password))return 0;
    while(1){
        printf("Counter number: ");
        result=scanf("%2d",&person.counter);
        if(result==EOF)return 0;
        char c;
        while(scanf("%c",&c)==1){
            if(c=='\n')break;
            person.counter=0;
        }
        if(result==0||person.counter<1||person.counter>99){
            printf("Invalid counter.\n");
            continue;
        }
        if(counterUsed(person.counter)==0)break;
        printf("Counter already occupied.\n");
    }
    fp=fopen("cashiers.txt","a");
    if(fp==NULL){
        printf("Cannot open cashiers.txt.\n");
        return 0;
    }
    saved=fprintf(fp,"%s,%s,%s,%02d\n",person.id,person.name,person.password,person.counter);
    closed=fclose(fp);
    if(saved<0||closed!=0){
        printf("Cannot save Cashier.\n");
        return 0;
    }
    cashiers[cashierCount]=person;
    cashierCount++;
    printf("Cashier registered successfully.\n");
    return 1;
}
void showStaff(void){
    printf("\n============== STAFF LIST ==============\n");
    printf("Manager: %s  (%s)\n",manager.name,manager.id);
    printf("\nASSISTANT MANAGER\n");
    for(int i=0;i<assistantCount;i++){
        printf("%-19s  %s\n",assistants[i].id,assistants[i].name);
    }
    printf("\nCASHIERS\n");
    for(int i=0;i<cashierCount;i++){
        printf("Counter %02d   %-19s  %s\n",cashiers[i].counter,cashiers[i].id,cashiers[i].name);
    }
    printf("========================================\n");
}
void managerMenu(void){
    char option[100];
    while(1){
        printf("\n============= MANAGER MENU =============\n");
        printf("Signed in: %s\n",manager.name);
        printf("Assistant managers: %d    Cashiers: %d\n\n",assistantCount,cashierCount);
        printf("  1. Register Assistant Manager\n");
        printf("  2. View Staff List\n");
        printf("  3. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-3): ");
        if(scanf("%99s",option)!=1)return;
        if(strcmp(option,"1")==0)registerAssistant();
        else if(strcmp(option,"2")==0)showStaff();
        else if(strcmp(option,"3")==0)return;
        else printf("Invalid choice.\n");
    }
}
void managerLogin(void){
    char password[100];
    int result;
    if(hasManager==0){
        printf("No manager account. Please register.\n");
        result=registerManager();
        if(result==0)return;
    }else{
        printf("\n=========== MANAGER SIGN IN ============\n");
        printf("Manager: %s\n",manager.name);
        printf("Manager Password: ");
        result=scanf("%99s",password);
        if(result!=1)return;
        if(strcmp(password,manager.password)!=0){
            printf("Incorrect password.\n");
            return;
        }
    }
    managerMenu();
}
void assistantMenu(char name[]){
    char option[100];
    while(1){
        printf("\n======== ASSISTANT MANAGER MENU ========\n");
        printf("Signed in: %s\nRegistered cashiers: %d\n\n",name,cashierCount);
        printf("  1. Register Cashier\n");
        printf("  2. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-2): ");
        if(scanf("%99s",option)!=1)return;
        if(strcmp(option,"1")==0)registerCashier();
        else if(strcmp(option,"2")==0)return;
        else printf("Invalid choice.\n");
    }
}
void assistantLogin(void){
    char id[100],password[100];
    int result;
    if(assistantCount==0){
        printf("No assistant manager registered.\n");
        return;
    }
    printf("\n====== ASSISTANT MANAGER SIGN IN =======\n");
    printf("Assistant Manager ID: ");
    result=scanf("%99s",id);
    if(result!=1)return;
    printf("Assistant Manager Password: ");
    result=scanf("%99s",password);
    if(result!=1)return;
    for(int i=0;i<assistantCount;i++){
        if(strcmp(id,assistants[i].id)==0 && strcmp(password,assistants[i].password)==0){
            assistantMenu(assistants[i].name);
            return;
        }
    }
    printf("Invalid Assistant Manager ID or password.\n");
}
void cashierMenu(struct Cashier user){
    char option[100];
    while(1){
        printf("\n============= CASHIER MENU =============\n");
        printf("Signed in: %s    Counter: %02d\n\n",user.name,user.counter);
        printf("  1. New Transaction\n");
        printf("  2. View My Receipt\n");
        printf("  3. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-3): ");
        if(scanf("%99s",option)!=1)return;
        if(strcmp(option,"1")==0)shoppingSystem(user.id,user.name,user.counter);
        else if(strcmp(option,"2")==0)viewReceipt(user.id,user.counter);
        else if(strcmp(option,"3")==0)return;
        else printf("Invalid choice.\n");
    }
}
void cashierLogin(void){
    char id[100],password[100];
    int result;
    printf("\n=========== CASHIER SIGN IN ============\n");
    printf("Cashier ID: ");
    result=scanf("%99s",id);
    if(result!=1)return;
    printf("Cashier Password: ");
    result=scanf("%99s",password);
    if(result!=1)return;
    for(int i=0;i<cashierCount;i++){
        if(strcmp(id,cashiers[i].id)==0){
            if(strcmp(password,cashiers[i].password)==0){
                cashierMenu(cashiers[i]);
                return;
            }
        }
    }
    printf("Invalid Cashier ID or password.\n");
}
int main(void){
    char option[100];
    int result;
    while(1){
        printf("\n======== FRUIT SALES MANAGEMENT ========\n");
        printf("  1. Manager\n");
        printf("  2. Assistant Manager\n");
        printf("  3. Cashier\n");
        printf("  4. Exit\n");
        printf("========================================\n");
        printf("Enter your choice (1-4): ");
        result=scanf("%99s",option);
        if(result!=1)break;
        if(strcmp(option,"1")==0){
            if(loadStaff()==1)managerLogin();
        }else if(strcmp(option,"2")==0){
            if(loadStaff()==1)assistantLogin();
        }else if(strcmp(option,"3")==0){
            if(loadStaff()==1)cashierLogin();
        }else if(strcmp(option,"4")==0){
            break;
        }else{
            printf("Please enter a number from 1 to 4.\n");
        }
    }
    return 0;
}
