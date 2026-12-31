#include <string.h>
#include "system.h"
struct Staff{
    char id[20];
    char name[50];
    char password[32];
    int counter;
};
struct Staff manager,assistants[100],cashiers[99];
int hasManager=0;
int assistantCount=0;
int cashierCount=0;
char readChoice(void){
    char choice;
    int ch;
    if(scanf(" %c",&choice)!=1)return '\0';
    ch=getchar();
    if(ch!='\n'&&ch!=EOF){
        while(ch!='\n'&&ch!=EOF)ch=getchar();
        return '\0';
    }
    return choice;
}
void loadStaff(void){
    FILE *fp;
    hasManager=0;
    assistantCount=0;
    cashierCount=0;
    fp=fopen("manager.txt","r");
    if(fp!=NULL){
        if(fscanf(fp," %[^,],%[^,],%s",manager.id,manager.name,manager.password)==3){
            hasManager=1;
        }
        fclose(fp);
    }
    fp=fopen("assistants.txt","r");
    if(fp!=NULL){
        while(fscanf(fp," %[^,],%[^,],%s",assistants[assistantCount].id,assistants[assistantCount].name,assistants[assistantCount].password)==3){
            assistantCount++;
        }
        fclose(fp);
    }
    fp=fopen("cashiers.txt","r");
    if(fp!=NULL){
        while(fscanf(fp," %[^,],%[^,],%[^,],%d",cashiers[cashierCount].id,cashiers[cashierCount].name,cashiers[cashierCount].password,&cashiers[cashierCount].counter)==4){
            cashierCount++;
        }
        fclose(fp);
    }
}
void registerManager(void){
    FILE *fp;
    printf("\n=========== REGISTER MANAGER ===========\n");
    printf("Manager ID: ");
    scanf("%s",manager.id);
    printf("Manager Name: ");
    scanf(" %[^\n]",manager.name);
    printf("Manager Password: ");
    scanf("%s",manager.password);
    fp=fopen("manager.txt","w");
    if(fp!=NULL){
        fprintf(fp,"%s,%s,%s\n",manager.id,manager.name,manager.password);
        fclose(fp);
    }
    hasManager=1;
    printf("Manager registered successfully.\n");
}
void registerAssistant(void){
    struct Staff p;
    FILE *fp;
    printf("\n====== REGISTER ASSISTANT MANAGER ======\n");
    printf("Assistant Manager ID: ");
    scanf("%s",p.id);
    printf("Assistant Manager Name: ");
    scanf(" %[^\n]",p.name);
    printf("Assistant Manager Password: ");
    scanf("%s",p.password);
    fp=fopen("assistants.txt","a");
    if(fp!=NULL){
        fprintf(fp,"%s,%s,%s\n",p.id,p.name,p.password);
        fclose(fp);
    }
    assistants[assistantCount]=p;
    assistantCount++;
    printf("Assistant Manager registered successfully.\n");
}
void registerCashier(void){
    struct Staff p;
    FILE *fp;
    printf("\n=========== REGISTER CASHIER ===========\n");
    printf("Cashier ID: ");
    scanf("%s",p.id);
    printf("Cashier Name: ");
    scanf(" %[^\n]",p.name);
    printf("Cashier Password: ");
    scanf("%s",p.password);
    while(1){
        int ok,ch;
        printf("Counter number (1-99): ");
        ok=(scanf("%d",&p.counter)==1);
        ch=getchar();
        if(ok&&(ch=='\n'||ch==EOF)&&p.counter>=1&&p.counter<=99)break;
        while(ch!='\n'&&ch!=EOF)ch=getchar();
        printf("Invalid input. Please try again.\n");
    }
    fp=fopen("cashiers.txt","a");
    if(fp!=NULL){
        fprintf(fp,"%s,%s,%s,%02d\n",p.id,p.name,p.password,p.counter);
        fclose(fp);
    }
    cashiers[cashierCount]=p;
    cashierCount++;
    printf("Cashier registered successfully.\n");
}
void showStaff(void){
    int i;
    printf("\n============== STAFF LIST ==============\n");
    printf("Manager: %s (%s)\n",manager.name,manager.id);
    printf("\nASSISTANT MANAGER\n");
    for(i=0;i<assistantCount;i++){
        printf("%-19s %s\n",assistants[i].id,assistants[i].name);
    }
    printf("\nCASHIERS\n");
    for(i=0;i<cashierCount;i++){
        printf("Counter %02d %-19s %s\n",cashiers[i].counter,cashiers[i].id,cashiers[i].name);
    }
    printf("========================================\n");
}
void managerMenu(void){
    char option;
    while(1){
        printf("\n============= MANAGER MENU =============\n");
        printf("Signed in: %s\n",manager.name);
        printf("Assistant managers: %d Cashiers: %d\n\n",assistantCount,cashierCount);
        printf("1. Register Assistant Manager\n");
        printf("2. View Staff List\n");
        printf("3. Weekly Sales Report\n");
        printf("4. Monthly Sales Report\n");
        printf("5. Monthly Best Selling Products\n");
        printf("6. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-6): ");
        option=readChoice();
        switch(option){
            case '1':
                registerAssistant();
                break;
            case '2':
                showStaff();
                break;
            case '3':
                weeklySalesReport();
                break;
            case '4':
                monthlySalesReport();
                break;
            case '5':
                bestSellingProducts();
                break;
            case '6':
                return;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
    }
}
void managerLogin(void){
    char password[32];
    if(hasManager==0){
        printf("No manager account. Please register.\n");
        registerManager();
        managerMenu();
    }else{
        printf("\n=========== MANAGER SIGN IN ============\n");
        printf("Manager: %s\n",manager.name);
        printf("Manager Password: ");
        scanf("%s",password);
        if(strcmp(password,manager.password)==0){
            managerMenu();
        }else{
            printf("Incorrect password.\n");
        }
    }
}
void assistantMenu(char name[]){
    char option;
    while(1){
        printf("\n======== ASSISTANT MANAGER MENU ========\n");
        printf("Signed in: %s\nRegistered cashiers: %d\n\n",name,cashierCount);
        printf("1. Register Cashier\n");
        printf("2. Daily Sales Report\n");
        printf("3. Transactions by Counter\n");
        printf("4. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-4): ");
        option=readChoice();
        switch(option){
            case '1':
                registerCashier();
                break;
            case '2':
                dailySalesReport();
                break;
            case '3':
                transactionReportByCounter();
                break;
            case '4':
                return;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
    }
}
void assistantLogin(void){
    char id[20],password[32];
    int i;
    if(assistantCount==0){
        printf("No assistant manager registered.\n");
        return;
    }
    printf("\n====== ASSISTANT MANAGER SIGN IN =======\n");
    printf("Assistant Manager ID: ");
    scanf("%s",id);
    printf("Assistant Manager Password: ");
    scanf("%s",password);
    for(i=0;i<assistantCount;i++){
        if(strcmp(id,assistants[i].id)==0&&strcmp(password,assistants[i].password)==0){
            assistantMenu(assistants[i].name);
            return;
        }
    }
    printf("Invalid Assistant Manager ID or password.\n");
}
void cashierMenu(struct Staff user){
    char option;
    while(1){
        printf("\n============= CASHIER MENU =============\n");
        printf("Signed in: %s Counter: %02d\n\n",user.name,user.counter);
        printf("1. New Transaction\n");
        printf("2. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-2): ");
        option=readChoice();
        switch(option){
            case '1':
                shoppingSystem(user.id,user.name,user.counter);
                break;
            case '2':
                return;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
    }
}
void cashierLogin(void){
    char id[20],password[32];
    int i;
    printf("\n=========== CASHIER SIGN IN ============\n");
    printf("Cashier ID: ");
    scanf("%s",id);
    printf("Cashier Password: ");
    scanf("%s",password);
    for(i=0;i<cashierCount;i++){
        if(strcmp(id,cashiers[i].id)==0&&strcmp(password,cashiers[i].password)==0){
            cashierMenu(cashiers[i]);
            return;
        }
    }
    printf("Invalid Cashier ID or password.\n");
}
int main(void){
    char option;
    while(1){
        printf("\n======== FRUIT SALES MANAGEMENT ========\n");
        printf("1. Manager\n");
        printf("2. Assistant Manager\n");
        printf("3. Cashier\n");
        printf("4. Exit\n");
        printf("========================================\n");
        printf("Enter your choice (1-4): ");
        option=readChoice();
        switch(option){
            case '1':
                loadStaff();
                managerLogin();
                break;
            case '2':
                loadStaff();
                assistantLogin();
                break;
            case '3':
                loadStaff();
                cashierLogin();
                break;
            case '4':
                return 0;
            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
    }
    return 0;
}