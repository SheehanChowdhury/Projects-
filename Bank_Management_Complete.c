// Banking System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

struct pass {
    char username[50];
    int day, month, year;
    char phoneNum[12];
    char ssn[10];
    char fName[25];
    char lName[25];
    char address[50];
    char accType[20];
    char accNumber[13]; 
    char password[50];  
};

struct money {
    char reciever[50];
    char sender[50];
    long int money1;
};

// Cursor position
void cursor(int x, int y) {
    printf("\033[%d;%dH", y, x);
    fflush(stdout);
}

// Masked inputs
void getMaskedInput(char *input, int maxLength) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO,&oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO);
    tcsetattr(STDIN_FILENO,TCSANOW,&newt);

    int i = 0;
    char ch;
    while(i < maxLength-1 && (ch = getchar()) != '\n') {
        input[i++] = ch;
        printf("*");
    }
    input[i] = '\0';
    tcsetattr(STDIN_FILENO,TCSANOW,&oldt);
    printf("\n");
}

// Random alphanumeric account number
void generateAccountNumber(char *accNumber) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for(int i=0;i<12;i++)
        accNumber[i] = charset[rand() % (sizeof(charset)-1)];
    accNumber[12]='\0';
}

// Functions
void account(void);
void created(void);
void login(void);
void loginsu(void);
void display(char*);
void transferMoney(void);
void checkbalance(char username2[]);
void logout(void);

// Main
int main() {
    srand(time(NULL));
    int choice;

    system("clear");
    cursor(20,3); printf("Banking Management System\n");
    cursor(18,5); printf("--------------------------");
    cursor(20,10); printf("1. Create New Account\n");
    cursor(20,12); printf("2. Sign In\n");
    cursor(20,14); printf("3. Exit\n");
    printf("Enter Your Choice: ");
    scanf("%d",&choice);
    getchar();

    switch(choice) {
        case 1: system("clear"); account(); break;
        case 2: login(); break;
        case 3: exit(0); break;
    }
}

// Create account
void account(void) {
    FILE *fp;
    struct pass u1;
    char password[50];
    int typeChoice;
    int duplicate;

    fp = fopen("username.txt","ab+");
    if(!fp){ printf("Error opening file\n"); return; }

    system("clear");
    printf("Create Account\n");

    printf("First Name: "); scanf("%s", u1.fName); getchar();
    printf("Last Name: "); scanf("%s", u1.lName); getchar();

    do {
        printf("Address: ");
        fgets(u1.address,sizeof(u1.address),stdin);
        u1.address[strcspn(u1.address,"\n")]=0;
    } while(strlen(u1.address)==0);

    do {
        typeChoice = 0;
        while(typeChoice !=1 && typeChoice !=2){
            printf("Account Type (1. Checking, 2. Savings): ");
            scanf("%d",&typeChoice); getchar();
        }
        strcpy(u1.accType,(typeChoice==1)?"Checking":"Savings");
    } while(0);

    printf("Date of Birth\nDay: "); scanf("%d",&u1.day);
    printf("Month: "); scanf("%d",&u1.month);
    printf("Year: "); scanf("%d",&u1.year); getchar();

    printf("Phone Number: "); scanf("%s", u1.phoneNum); getchar();

    // User check
    do {
        duplicate = 0;
        printf("Username: "); scanf("%s", u1.username); getchar();

        FILE *check = fopen("username.txt","rb");
        struct pass temp;
        if(check){
            while(fread(&temp,sizeof(temp),1,check)){
                if(strcmp(temp.username,u1.username)==0){
                    printf("Username already exists! Try again.\n");
                    duplicate = 1;
                    break;
                }
            }
            fclose(check);
        }
    } while(duplicate);

    // SSN check
    do {
        duplicate = 0;
        printf("Social Security Number: ");
        getMaskedInput(u1.ssn,sizeof(u1.ssn));

        FILE *check = fopen("username.txt","rb");
        struct pass temp;
        if(check){
            while(fread(&temp,sizeof(temp),1,check)){
                if(strcmp(temp.ssn,u1.ssn)==0){
                    printf("SSN already exists! Try again.\n");
                    duplicate = 1;
                    break;
                }
            }
            fclose(check);
        }
    } while(duplicate);

    printf("Password: ");
    getMaskedInput(u1.password,sizeof(u1.password));

    generateAccountNumber(u1.accNumber);

    fwrite(&u1,sizeof(u1),1,fp);
    fclose(fp);
    created();
}

void created(void){
    system("clear");
    printf("Creating Account...\n");
    for(long long i=0;i<200000000;i++){ i++; i--; }

    cursor(30,10); printf("Account Created Successfully\n");
    cursor(0,20); printf("Press Enter to Login");
    getchar();
    login();
}

// Login
void login(void){
    char username[50], password[50];
    FILE *fp;
    struct pass u1;
    int found=0;

    fp=fopen("username.txt","rb");
    if(!fp){ printf("ERROR\n"); return; }

    system("clear");
    cursor(34,2); printf("Account Login\n");
    cursor(35,10); printf("Username: "); scanf("%s",username); getchar();
    cursor(35,12); printf("Password: "); getMaskedInput(password,50);

    while(fread(&u1,sizeof(u1),1,fp)){
        if(strcmp(username,u1.username)==0 && strcmp(password,u1.password)==0){
            found=1;
            break;
        }
    }
    fclose(fp);

    if(found){
        loginsu();
        display(username);
    } else {
        printf("\nInvalid username or password\n");
    }
}

// Login Success
void loginsu(void){
    system("clear");
    printf("Retrieving Account Info...\n");
    for(long long i=0;i<20000000;i++){ i++; i--; }
    cursor(30,10); printf("Login Successful\n");
    cursor(0,20); printf("Press Enter to Continue\n");
    getchar();
}

// Display
void display(char username1[]){
    FILE *fp;
    int choice;
    struct pass u1;

    system("clear");
    fp=fopen("username.txt","rb");
    if(!fp){ printf("ERROR\n"); return; }

    while(fread(&u1,sizeof(u1),1,fp)){
        if(strcmp(username1,u1.username)==0){
            cursor(30,1); printf("Welcome, %s %s", u1.fName,u1.lName);

            char maskedSSN[11];
            int len=strlen(u1.ssn);
            for(int i=0;i<len-4;i++) maskedSSN[i]='*';
            for(int i=len-4;i<len;i++) maskedSSN[i]=u1.ssn[i];
            maskedSSN[len]='\0';

            cursor(55,6); printf("Account Info");
            cursor(55,10); printf("NAME: %s %s",u1.fName,u1.lName);
            cursor(55,12); printf("SSN: %s",maskedSSN);
            cursor(55,14); printf("Phone: %s",u1.phoneNum);
            cursor(55,16); printf("DOB: %d-%d-%d",u1.month,u1.day,u1.year);
            cursor(55,18); printf("Address: %s",u1.address);
            cursor(55,20); printf("Account Type: %s",u1.accType);
            cursor(55,22); printf("Account Number: %s",u1.accNumber);
        }
    }
    fclose(fp);

    cursor(0,9);
    printf("1. Balance\n2. Transfer Money\n3. Log Out\n4. Exit\n");
    printf("Enter Your Choice: "); scanf("%d",&choice); getchar();

    switch(choice){
        case 1: checkbalance(username1); break;
        case 2: transferMoney(); break;
        case 3: logout(); login(); break;
        case 4: exit(0); break;
    }
}

// Transfer
void transferMoney(void){
    int i,j;
    FILE *fp,*fm;
    struct pass u1;
    struct money m1;
    char usernamet[50], usernamep[50];

    system("clear");
    fp=fopen("username.txt","rb");
    fm=fopen("mon.txt","ab");

    cursor(33,4); printf("---- TRANSFER MONEY ----");
    cursor(33,11); printf("FROM (your username): "); scanf("%s",usernamet); getchar();
    cursor(33,13); printf("TO (username of person): "); scanf("%s",usernamep); getchar();

    while(fread(&u1,sizeof(u1),1,fp)){
        if(strcmp(usernamep,u1.username)==0){
            strcpy(m1.reciever,u1.username);
            strcpy(m1.sender,usernamet);
        }
    }

    cursor(33,16); printf("ENTER THE AMOUNT TO BE TRANSFERRED: "); scanf("%ld",&m1.money1);

    fwrite(&m1,sizeof(m1),1,fm);

    cursor(0,26); printf("------------------------------------------------------------");
    cursor(0,28); printf("Transferring amount, Please wait..");
    cursor(10,27);
    for(i=0;i<70;i++){
        for(j=0;j<1200000;j++){ j++; j--; }
        printf("*");
    }

    cursor(33,40); printf("AMOUNT SUCCESSFULLY TRANSFERRED....");
    getchar(); getchar();

    fclose(fp); fclose(fm);
    display(usernamet);
}

// Balance
void checkbalance(char username2[]){
    FILE *fm;
    struct money m1;
    int i=1,summoney=0;

    system("clear");
    fm=fopen("mon.txt","rb");

    int k=5,l=10,m=30,n=10,u=60,v=10;
    cursor(30,2); printf("==== BALANCE DASHBOARD ====");
    cursor(30,3); printf("***************************");
    cursor(k,l); printf("S no.");
    cursor(m,n); printf("TRANSACTION ID");
    cursor(u,v); printf("AMOUNT");

    while(fread(&m1,sizeof(m1),1,fm)){
        if(strcmp(username2,m1.reciever)==0){
            cursor(k,++l); printf("%d",i++);
            cursor(m,++n); printf("%s",m1.sender);
            cursor(u,++v); printf("%ld",m1.money1);
            summoney += m1.money1;
        }
    }

    cursor(80,10); printf("TOTAL AMOUNT");
    cursor(80,12); printf("%d",summoney);

    getchar(); getchar();
    fclose(fm);
    display(username2);
}

// Logout
void logout(void){
    system("clear");
    printf("Please wait, logging out");
    for(int i=0;i<10;i++){
        for(long long j=0;j<25000000;j++){ j++; j--; }
        printf(".");
    }
    cursor(30,10); printf("Sign out successfully..\n");
    cursor(0,20); printf("Press Enter to continue..");
    getchar(); getchar();
}
