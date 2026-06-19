#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount() {
    struct Account a;
    FILE *fp = fopen("accounts.dat", "ab");

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Deposit: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("\nAccount Created Successfully!\n");
}

void deposit() {
    int accNo, found = 0;
    float amount;
    struct Account a;

    FILE *fp = fopen("accounts.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            a.balance += amount;
            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);
            found = 1;
            printf("\nDeposit Successful!\n");
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

void withdraw() {
    int accNo, found = 0;
    float amount;
    struct Account a;

    FILE *fp = fopen("accounts.dat", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            if (a.balance >= amount) {
                a.balance -= amount;
                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);
                printf("\nWithdrawal Successful!\n");
            } else {
                printf("\nInsufficient Balance!\n");
            }
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

void balanceEnquiry() {
    int accNo, found = 0;
    struct Account a;

    FILE *fp = fopen("accounts.dat", "rb");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            printf("\nAccount Number : %d", a.accNo);
            printf("\nAccount Holder : %s", a.name);
            printf("\nBalance        : %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nAccount Not Found!\n");

    fclose(fp);
}

void displayAccounts() {
    struct Account a;
    FILE *fp = fopen("accounts.dat", "rb");

    printf("\n----- ACCOUNT DETAILS -----\n");

    while (fread(&a, sizeof(a), 1, fp)) {
        printf("\nAccount No : %d", a.accNo);
        printf("\nName       : %s", a.name);
        printf("\nBalance    : %.2f\n", a.balance);
    }

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n\n===== BANK MANAGEMENT SYSTEM =====");
        printf("\n1. Create Account");
        printf("\n2. Deposit");
        printf("\n3. Withdraw");
        printf("\n4. Balance Enquiry");
        printf("\n5. Display All Accounts");
        printf("\n6. Exit");
        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                balanceEnquiry();
                break;
            case 5:
                displayAccounts();
                break;
            case 6:
                printf("\nThank You!\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
        }
    } while (choice != 6);

    return 0;
}