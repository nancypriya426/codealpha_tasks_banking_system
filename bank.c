
 * Program  : BANK ACCOUNT MANAGMENT SYSTEM
 * Task     : DEPOSIT, WITHDRAW, BALANCE ENQUIRY,DISPLAY ALL ACCOUNTS, EXIT
 * Author   : Nancy Priya
 * Date     : June 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ─── Constants ─────────────────────────────────────────── */
#define MAX_NAME      50
#define DATA_FILE     "accounts.dat"
#define TRANS_FILE    "transactions.txt"

/* ─── Structure Definitions ─────────────────────────────── */

typedef struct {
    int    accountNumber;
    char   holderName[MAX_NAME];
    float  balance;
} Account;

typedef struct {
    int   accountNumber;
    char  type[15];       /* "DEPOSIT" / "WITHDRAW" */
    float amount;
    float balanceAfter;
} Transaction;

/* ─── Function Prototypes ───────────────────────────────── */
void  createAccount(void);
void  deposit(void);
void  withdraw(void);
void  balanceEnquiry(void);
void  displayAllAccounts(void);
int   findAccount(int accNo, Account *acc);
void  updateAccount(Account acc);
void  logTransaction(Transaction t);
void  printSeparator(void);
void  printHeader(const char *title);
int   mainMenu(void);

/* ════════════════════════════════════════════════════════════
 *                        MAIN
 * ════════════════════════════════════════════════════════════ */
int main(void) {
    int choice;

    printf("\n");
    printSeparator();
    printf("     WELCOME TO SECURE BANK MANAGEMENT SYSTEM\n");
    printSeparator();

    do {
        choice = mainMenu();
        switch (choice) {
            case 1: createAccount();    break;
            case 2: deposit();          break;
            case 3: withdraw();         break;
            case 4: balanceEnquiry();   break;
            case 5: displayAllAccounts(); break;
            case 6:
                printf("\n  Thank you for banking with us. Goodbye!\n");
                printSeparator();
                break;
            default:
                printf("\n  [!] Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

/* ─── Menu ──────────────────────────────────────────────── */
int mainMenu(void) {
    int choice;
    printf("\n");
    printSeparator();
    printf("  MAIN MENU\n");
    printSeparator();
    printf("  1. Create New Account\n");
    printf("  2. Deposit Money\n");
    printf("  3. Withdraw Money\n");
    printf("  4. Balance Enquiry\n");
    printf("  5. Display All Accounts\n");
    printf("  6. Exit\n");
    printSeparator();
    printf("  Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

/* ─── Create Account ────────────────────────────────────── */
void createAccount(void) {
    Account acc;
    FILE   *fp;

    printHeader("CREATE NEW ACCOUNT");

    printf("  Enter Account Number : ");
    scanf("%d", &acc.accountNumber);

    /* Check for duplicate */
    Account temp;
    if (findAccount(acc.accountNumber, &temp)) {
        printf("\n  [!] Account %d already exists!\n", acc.accountNumber);
        return;
    }

    printf("  Enter Account Holder Name : ");
    getchar();                          /* flush newline */
    fgets(acc.holderName, MAX_NAME, stdin);
    acc.holderName[strcspn(acc.holderName, "\n")] = '\0';

    printf("  Enter Initial Deposit (Rs.) : ");
    scanf("%f", &acc.balance);

    if (acc.balance < 0) {
        printf("\n  [!] Initial deposit cannot be negative.\n");
        return;
    }

    /* Write to binary file */
    fp = fopen(DATA_FILE, "ab");
    if (!fp) {
        printf("\n  [!] Error opening file.\n");
        return;
    }
    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);

    /* Log the initial deposit */
    Transaction t = {acc.accountNumber, "DEPOSIT", acc.balance, acc.balance};
    logTransaction(t);

    printf("\n  [✓] Account created successfully!\n");
    printf("  Account No : %d\n", acc.accountNumber);
    printf("  Name       : %s\n", acc.holderName);
    printf("  Balance    : Rs. %.2f\n", acc.balance);
}

/* ─── Deposit ───────────────────────────────────────────── */
void deposit(void) {
    int     accNo;
    float   amount;
    Account acc;

    printHeader("DEPOSIT MONEY");

    printf("  Enter Account Number : ");
    scanf("%d", &accNo);

    if (!findAccount(accNo, &acc)) {
        printf("\n  [!] Account not found.\n");
        return;
    }

    printf("  Account Holder : %s\n", acc.holderName);
    printf("  Current Balance: Rs. %.2f\n", acc.balance);
    printf("  Enter Deposit Amount (Rs.): ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("\n  [!] Deposit amount must be positive.\n");
        return;
    }

    acc.balance += amount;
    updateAccount(acc);

    Transaction t = {accNo, "DEPOSIT", amount, acc.balance};
    logTransaction(t);

    printf("\n  [✓] Deposit Successful!\n");
    printf("  Amount Deposited : Rs. %.2f\n", amount);
    printf("  New Balance      : Rs. %.2f\n", acc.balance);
}

/* ─── Withdraw ──────────────────────────────────────────── */
void withdraw(void) {
    int     accNo;
    float   amount;
    Account acc;

    printHeader("WITHDRAW MONEY");

    printf("  Enter Account Number : ");
    scanf("%d", &accNo);

    if (!findAccount(accNo, &acc)) {
        printf("\n  [!] Account not found.\n");
        return;
    }

    printf("  Account Holder : %s\n", acc.holderName);
    printf("  Current Balance: Rs. %.2f\n", acc.balance);
    printf("  Enter Withdrawal Amount (Rs.): ");
    scanf("%f", &amount);

    if (amount <= 0) {
        printf("\n  [!] Withdrawal amount must be positive.\n");
        return;
    }
    if (amount > acc.balance) {
        printf("\n  [!] Insufficient balance! Available: Rs. %.2f\n", acc.balance);
        return;
    }

    acc.balance -= amount;
    updateAccount(acc);

    Transaction t = {accNo, "WITHDRAW", amount, acc.balance};
    logTransaction(t);

    printf("\n  [✓] Withdrawal Successful!\n");
    printf("  Amount Withdrawn : Rs. %.2f\n", amount);
    printf("  Remaining Balance: Rs. %.2f\n", acc.balance);
}

/* ─── Balance Enquiry ───────────────────────────────────── */
void balanceEnquiry(void) {
    int     accNo;
    Account acc;

    printHeader("BALANCE ENQUIRY");

    printf("  Enter Account Number : ");
    scanf("%d", &accNo);

    if (!findAccount(accNo, &acc)) {
        printf("\n  [!] Account not found.\n");
        return;
    }

    printf("\n");
    printSeparator();
    printf("  ACCOUNT DETAILS\n");
    printSeparator();
    printf("  Account Number : %d\n",    acc.accountNumber);
    printf("  Account Holder : %s\n",    acc.holderName);
    printf("  Balance        : Rs. %.2f\n", acc.balance);
    printSeparator();
}

/* ─── Display All Accounts ──────────────────────────────── */
void displayAllAccounts(void) {
    Account acc;
    FILE   *fp;
    int     count = 0;

    printHeader("ALL ACCOUNTS");

    fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("\n  [!] No accounts found (file missing).\n");
        return;
    }

    printf("  %-12s  %-25s  %12s\n", "Acc. No.", "Holder Name", "Balance (Rs.)");
    printSeparator();

    while (fread(&acc, sizeof(Account), 1, fp) == 1) {
        printf("  %-12d  %-25s  %12.2f\n",
               acc.accountNumber, acc.holderName, acc.balance);
        count++;
    }
    fclose(fp);

    printSeparator();
    printf("  Total Accounts: %d\n", count);
}

/* ─── Helper: Find Account ──────────────────────────────── */
/*  Returns 1 (found) and fills *acc, or 0 (not found).     */
int findAccount(int accNo, Account *acc) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;

    while (fread(acc, sizeof(Account), 1, fp) == 1) {
        if (acc->accountNumber == accNo) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ─── Helper: Update Account ────────────────────────────── */
/*  Re-writes the matching record in-place in the file.     */
void updateAccount(Account acc) {
    FILE   *fp;
    Account temp;

    fp = fopen(DATA_FILE, "r+b");
    if (!fp) return;

    while (fread(&temp, sizeof(Account), 1, fp) == 1) {
        if (temp.accountNumber == acc.accountNumber) {
            /* Step back one record and overwrite */
            fseek(fp, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp);
            break;
        }
    }
    fclose(fp);
}

/* ─── Helper: Log Transaction ───────────────────────────── */
void logTransaction(Transaction t) {
    FILE *fp = fopen(TRANS_FILE, "a");
    if (!fp) return;

    fprintf(fp,
            "AccNo: %-8d | %-8s | Amount: Rs. %10.2f | Balance After: Rs. %10.2f\n",
            t.accountNumber, t.type, t.amount, t.balanceAfter);
    fclose(fp);
}

/* ─── UI Helpers ────────────────────────────────────────── */
void printSeparator(void) {
    printf("  ================================================\n");
}

void printHeader(const char *title) {
    printf("\n");
    printSeparator();
    printf("  %s\n", title);
    printSeparator();
}