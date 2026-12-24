#include<stdio.h>
#include<string.h>
struct Manager{
    char id[20];
    char name[50];
    char password[32];
};
struct Assistant{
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
struct Manager manager;
struct Assistant assistant;
struct Cashier cashiers[3];
int hasManager=0;
int hasAssistant=0;
int cashierCount=0;
int loadManager(){
    FILE*fp;
    struct Manager person;
    int result;
    hasManager=0;
    fp=fopen("manager.txt","r");
    if(fp==NULL)return 0;
    while(1){
        result=fscanf(fp," %19[^,\r\n]",person.id);
        if(result==EOF)break;
        if(result!=1)break;
        if(hasManager==1)break;
        result=fscanf(fp,",%49[^,\r\n]",person.name);
        if(result!=1)break;
        result=fscanf(fp,",%31[^,\r\n]",person.password);
        if(result!=1)break;
        manager=person;
        hasManager=1;
    }
    fclose(fp);
    if(result==EOF)return 1;
    return 0;
}
int loadAssistant(){
    FILE*fp;
    struct Assistant person;
    int result;
    hasAssistant=0;
    fp=fopen("assistants.txt","r");
    if(fp==NULL)return 0;
    while(1){
        result=fscanf(fp," %19[^,\r\n]",person.id);
        if(result==EOF)break;
        if(result!=1)break;
        if(hasAssistant==1)break;
        result=fscanf(fp,",%49[^,\r\n]",person.name);
        if(result!=1)break;
        result=fscanf(fp,",%31[^,\r\n]",person.password);
        if(result!=1)break;
        assistant=person;
        hasAssistant=1;
    }
    fclose(fp);
    if(result==EOF)return 1;
    return 0;
}
int loadCashiers(){
    FILE*fp;
    struct Cashier person;
    int result;
    cashierCount=0;
    fp=fopen("cashiers.txt","r");
    if(fp==NULL)return 0;
    while(1){
        result=fscanf(fp," %19[^,\r\n]",person.id);
        if(result==EOF)break;
        if(result!=1)break;
        if(cashierCount==3)break;
        result=fscanf(fp,",%49[^,\r\n]",person.name);
        if(result!=1)break;
        result=fscanf(fp,",%31[^,\r\n]",person.password);
        if(result!=1)break;
        result=fscanf(fp,",%2d",&person.counter);
        if(result!=1)break;
        if(person.counter<1||person.counter>99)break;
        cashiers[cashierCount]=person;
        cashierCount++;
    }
    fclose(fp);
    if(result==EOF)return 1;
    return 0;
}
int loadStaff(){
    if(loadManager()==0){
        printf("Check manager.txt.\n");
        return 0;
    }
    if(loadAssistant()==0){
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
    if(hasAssistant==1){
        if(strcmp(assistant.id,id)==0)return 1;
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
int registerManager(){
    struct Manager person;
    FILE*fp;
    int result;
    int saved, closed;
    char input[100];
    printf("\n=========== REGISTER MANAGER ===========\n");
    while(1){
        printf("Manager ID: ");
        result=scanf("%99s",input);
        if(result!=1)return 0;
        if(strlen(input)>19||hasComma(input)==1){
            printf("Invalid Manager ID. The ID exceeds 19 bytes or contains a comma (,).\n");
            continue;
        }
        strcpy(person.id,input);
        if(idUsed(person.id)==0)break;
        printf("This ID is already in use.\n");
    }
    printf("Manager Name: ");
    result=scanf(" %99[^\n]",input);
    if(result!=1)return 0;
    if(strlen(input)>49||hasComma(input)==1){
        printf("Invalid name. The name exceeds 49 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(person.name,input);
    printf("Manager Password: ");
    result=scanf("%99s",input);
    if(result!=1)return 0;
    if(strlen(input)>31||hasComma(input)==1){
        printf("Invalid password. The password exceeds 31 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(person.password,input);
    fp=fopen("manager.txt","a");
    if(fp==NULL){
        printf("Cannot open manager.txt.\n");
        return 0;
    }
    saved=fprintf(fp,"%s,%s,%s\n",person.id,person.name,person.password);
    closed=fclose(fp);
    if(saved<0||closed!=0){
        printf("Cannot save Manager.\n");
        return 0;
    }
    manager=person;
    hasManager=1;
    printf("Manager registered successfully.\n");
    return 1;
}
int registerAssistant(){
    struct Assistant person;
    FILE*fp;
    int result;
    int saved,closed;
    char input[100];
    if(hasAssistant==1){
        printf("Assistant Manager already registered.\n");
        return 0;
    }
    printf("\n====== REGISTER ASSISTANT MANAGER ======\n");
    while(1){
        printf("Assistant Manager ID: ");
        result=scanf("%99s",input);
        if(result!=1)return 0;
        if(strlen(input)>19||hasComma(input)==1){
            printf("Invalid Assistant Manager ID. The ID exceeds 19 bytes or contains a comma (,).\n");
            continue;
        }
        strcpy(person.id,input);
        if(idUsed(person.id)==0)break;
        printf("This ID is already in use.\n");
    }
    printf("Assistant Manager Name: ");
    result=scanf(" %99[^\n]",input);
    if(result!=1)return 0;
    if(strlen(input)>49||hasComma(input)==1){
        printf("Invalid name. The name exceeds 49 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(person.name,input);
    printf("Assistant Manager Password: ");
    result=scanf("%99s",input);
    if(result!=1)return 0;
    if(strlen(input)>31||hasComma(input)==1){
        printf("Invalid password. The password exceeds 31 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(person.password,input);
    fp=fopen("assistants.txt","a");
    if(fp==NULL){
        printf("Cannot open assistants.txt.\n");
        return 0;
    }
    saved=fprintf(fp,"%s,%s,%s\n",person.id,person.name,person.password);
    closed=fclose(fp);
    if(saved<0||closed!=0){
        printf("Cannot save Assistant Manager.\n");
        return 0;
    }
    assistant=person;
    hasAssistant=1;
    printf("Assistant Manager registered successfully.\n");
    return 1;
}
int registerCashier(){
    struct Cashier person;
    FILE*fp;
    int result;
    int saved,closed;
    char input[100];
    if(cashierCount==3){
        printf("All 3 cashiers are registered.\n");
        return 0;
    }
    printf("\n=========== REGISTER CASHIER ===========\n");
    while(1){
        printf("Cashier ID: ");
        result=scanf("%99s",input);
        if(result!=1)return 0;
        if(strlen(input)>19||hasComma(input)==1){
            printf("Invalid Cashier ID. The ID exceeds 19 bytes or contains a comma (,).\n");
            continue;
        }
        strcpy(person.id,input);
        if(idUsed(person.id)==0)break;
        printf("This ID is already in use.\n");
    }
    printf("Cashier Name: ");
    result=scanf(" %99[^\n]",input);
    if(result!=1)return 0;
    if(strlen(input)>49||hasComma(input)==1){
        printf("Invalid name. The name exceeds 49 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(person.name,input);
    printf("Cashier Password: ");
    result=scanf("%99s",input);
    if(result!=1)return 0;
    if(strlen(input)>31||hasComma(input)==1){
        printf("Invalid password. The password exceeds 31 bytes or contains a comma (,).\n");
        return 0;
    }
    strcpy(person.password,input);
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
void showStaff(){
    printf("\n============== STAFF LIST ==============\n");
    printf("Manager: %s  (%s)\n",manager.name,manager.id);
    printf("\nASSISTANT MANAGER\n");
    if(hasAssistant==1){
        printf("%-19s  %s\n",assistant.id,assistant.name);
    }
    printf("\nCASHIERS\n");
    for(int i=0;i<cashierCount;i++){
        printf("Counter %02d   %-19s  %s\n",cashiers[i].counter,cashiers[i].id,cashiers[i].name);
    }
    printf("========================================\n");
}
void managerMenu(){
    char option[100];
    int result;
    while(1){
        printf("\n============= MANAGER MENU =============\n");
        printf("Signed in: %s\n",manager.name);
        printf("Assistant Manager: %d/1    Cashiers: %d/3\n\n",hasAssistant,cashierCount);
        printf("  1. Register Assistant Manager\n");
        printf("  2. View Staff List\n");
        printf("  3. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-3): ");
        result=scanf("%99s",option);
        if(result!=1)break;
        if(strcmp(option,"1")==0)registerAssistant();
        else if(strcmp(option,"2")==0)showStaff();
        else if(strcmp(option,"3")==0)return;
        else printf("Please enter a number from 1 to 3.\n");
    }
}
void managerLogin(){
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
void assistantMenu(){
    char option[100];
    int result;
    while(1){
        printf("\n======== ASSISTANT MANAGER MENU ========\n");
        printf("Registered cashiers: %d/3\n\n",cashierCount);
        printf("  1. Register Cashier\n");
        printf("  2. Log Out\n");
        printf("========================================\n");
        printf("Enter your choice (1-2): ");
        result=scanf("%99s",option);
        if(result!=1)break;
        if(strcmp(option,"1")==0)registerCashier();
        else if(strcmp(option,"2")==0)return;
        else printf("Please enter a number from 1 to 2.\n");
    }
}
void assistantLogin(){
    char id[100],password[100];
    int result;
    if(hasAssistant==0){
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
    if(strcmp(id,assistant.id)==0&&strcmp(password,assistant.password)==0){
        printf("Signed in: %s\n",assistant.name);
        assistantMenu();
        return;
    }
    printf("Invalid Assistant Manager ID or password.\n");
}
void cashierMenu(struct Cashier user){
    char option[100];
    int result;
    while(1){
        printf("\n============= CASHIER MENU =============\n");
        printf("Signed in: %s\n",user.name);
        printf("Counter: %02d\n\n",user.counter);
        printf("  1. Log Out\n");
        printf("========================================\n");
        printf("Enter 1 to log out: ");
        result=scanf("%99s",option);
        if(result!=1)break;
        if(strcmp(option,"1")==0)return;
        printf("Invalid choice.\n");
    }
}
void cashierLogin(){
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
int main(){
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
