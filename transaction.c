// Future Finance System
// Mini Project using C Programming
// Developed by Nikitha

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct User
{
    int accId;
    char customer[30];
    char branch[20];
    float deposit;
};

FILE *fp;

void displayMenu();
int checkLogin();

void addRecord();
void showRecords();
void searchRecord();
void updateRecord();
void deleteRecord();
void overallReport();

int main()
{
    int choice;

    // login checking
    if(checkLogin() == 0)
    {
        printf("\nWrong Login Details\n");
        return 0;
    }

    while(1)
    {
        displayMenu();

        printf("\n1. Add Record");
        printf("\n2. Display Records");
        printf("\n3. Search Record");
        printf("\n4. Update Deposit");
        printf("\n5. Delete Record");
        printf("\n6. Overall Report");
        printf("\n7. Exit");

        printf("\n\nEnter Choice : ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addRecord();
                break;

            case 2:
                showRecords();
                break;

            case 3:
                searchRecord();
                break;

            case 4:
                updateRecord();
                break;

            case 5:
                deleteRecord();
                break;

            case 6:
                overallReport();
                break;

            case 7:
                printf("\nProgram Ended\n");
                exit(0);

            default:
                printf("\nInvalid Choice\n");
        }
    }

    return 0;
}

// heading function
void displayMenu()
{
    printf("\n\n=================================");
    printf("\n      FUTURE FINANCE SYSTEM");
    printf("\n=================================\n");
}

// login function
int checkLogin()
{
    char user[20];
    char pass[20];

    printf("\n========== LOGIN ==========\n");

    printf("Username : ");
    scanf("%s",user);

    printf("Password : ");
    scanf("%s",pass);

    if(strcmp(user,"nikitha")==0 &&
       strcmp(pass,"future2026")==0)
    {
        return 1;
    }

    return 0;
}

// adding new record
void addRecord()
{
    struct User u;

    fp = fopen("financeinfo.dat","ab");

    if(fp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Account ID : ");
    scanf("%d",&u.accId);

    printf("Enter Customer Name : ");
    scanf("%s",u.customer);

    printf("Enter Branch Name : ");
    scanf("%s",u.branch);

    printf("Enter Deposit Amount : ");
    scanf("%f",&u.deposit);

    fwrite(&u,sizeof(u),1,fp);

    fclose(fp);

    printf("\nRecord Added Successfully\n");
}

// viewing all records
void showRecords()
{
    struct User u;

    fp = fopen("financeinfo.dat","rb");

    if(fp == NULL)
    {
        printf("\nNo Records Available\n");
        return;
    }

    printf("\n=================================================");
    printf("\nID\tCUSTOMER\tBRANCH\t\tDEPOSIT");
    printf("\n=================================================\n");

    while(fread(&u,sizeof(u),1,fp))
    {
        printf("%d\t%s\t\t%s\t\t%.2f\n",
               u.accId,
               u.customer,
               u.branch,
               u.deposit);
    }

    fclose(fp);
}

// searching record
void searchRecord()
{
    struct User u;

    int id;
    int found = 0;

    fp = fopen("financeinfo.dat","rb");

    if(fp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Account ID : ");
    scanf("%d",&id);

    while(fread(&u,sizeof(u),1,fp))
    {
        if(u.accId == id)
        {
            printf("\nRecord Found\n");

            printf("\nAccount ID      : %d",u.accId);
            printf("\nCustomer Name   : %s",u.customer);
            printf("\nBranch Name     : %s",u.branch);
            printf("\nDeposit Amount  : %.2f\n",u.deposit);

            found = 1;
            break;
        }
    }

    if(found == 0)
    {
        printf("\nRecord Not Found\n");
    }

    fclose(fp);
}

// updating deposit amount
void updateRecord()
{
    struct User u;

    FILE *temp;

    int id;
    int found = 0;

    float amount;

    fp = fopen("financeinfo.dat","rb");
    temp = fopen("temp.dat","wb");

    if(fp == NULL || temp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Account ID : ");
    scanf("%d",&id);

    while(fread(&u,sizeof(u),1,fp))
    {
        if(u.accId == id)
        {
            found = 1;

            printf("\nCurrent Deposit : %.2f",u.deposit);

            printf("\nEnter Amount");
            printf("\n(+ value = Add)");
            printf("\n(- value = Reduce)");
            printf("\nAmount : ");
            scanf("%f",&amount);

            if(u.deposit + amount < 0)
            {
                printf("\nInsufficient Deposit\n");
            }
            else
            {
                u.deposit = u.deposit + amount;

                printf("\nUpdated Deposit : %.2f\n",u.deposit);
            }
        }

        fwrite(&u,sizeof(u),1,temp);
    }

    fclose(fp);
    fclose(temp);

    remove("financeinfo.dat");
    rename("temp.dat","financeinfo.dat");

    if(found == 0)
    {
        printf("\nAccount ID Not Found\n");
    }
}

// deleting record
void deleteRecord()
{
    struct User u;

    FILE *temp;

    int id;
    int found = 0;

    fp = fopen("financeinfo.dat","rb");
    temp = fopen("temp.dat","wb");

    if(fp == NULL || temp == NULL)
    {
        printf("\nFile Error\n");
        return;
    }

    printf("\nEnter Account ID to Delete : ");
    scanf("%d",&id);

    while(fread(&u,sizeof(u),1,fp))
    {
        if(u.accId == id)
        {
            found = 1;
        }
        else
        {
            fwrite(&u,sizeof(u),1,temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("financeinfo.dat");
    rename("temp.dat","financeinfo.dat");

    if(found == 1)
    {
        printf("\nRecord Deleted Successfully\n");
    }
    else
    {
        printf("\nRecord Not Found\n");
    }
}

// showing overall summary
void overallReport()
{
    struct User u;

    int total = 0;
    float sum = 0;

    fp = fopen("financeinfo.dat","rb");

    if(fp == NULL)
    {
        printf("\nNo Data Available\n");
        return;
    }

    while(fread(&u,sizeof(u),1,fp))
    {
        total++;
        sum += u.deposit;
    }

    fclose(fp);

    printf("\n========== OVERALL REPORT ==========");

    printf("\nTotal Records : %d",total);
    printf("\nTotal Deposit : %.2f\n",sum);
}