#include <stdio.h>
#include <stdlib.h>

#define NAME_LENGTH 100

typedef struct Account {
    int accountNumber;
    char name[NAME_LENGTH];
    float balance;
    struct Account *next;
} Account;

/* Asks the user for the information for one account. */
void inputAccount(Account *account)
{
    printf("Enter the account number: ");
    scanf("%d", &account->accountNumber);

    printf("Enter the name for the account: ");
    scanf(" %99[^\n]", account->name);

    printf("Enter the balance: ");
    scanf("%f", &account->balance);
}

/* Displays the information stored in one account. */
void displayAccount(const Account *account)
{
    printf("Account number: %d  name: %s  balance %.2f\n",
           account->accountNumber, account->name, account->balance);
}

/* Displays every account in the linked list. */
void displayAllAccounts(const Account *head)
{
    const Account *currentAccount = head;

    while (currentAccount != NULL) {
        displayAccount(currentAccount);
        currentAccount = currentAccount->next;
    }
}

/* Finds an account by account number and returns its address, or null. */
Account *findAccount(Account *head, int accountNumber)
{
    Account *currentAccount = head;

    while (currentAccount != NULL) {
        if (currentAccount->accountNumber == accountNumber) {
            return currentAccount;
        }
        currentAccount = currentAccount->next;
    }

    return NULL;
}

/* Adds a new account to the end of the list. */
void addAccount(Account **head)
{
    Account *newAccount = malloc(sizeof *newAccount);

    if (newAccount == NULL) {
        fprintf(stderr, "Unable to allocate memory for the account.\n");
        return;
    }

    newAccount->next = NULL;
    inputAccount(newAccount);

    if (*head == NULL) {
        *head = newAccount;
    } else {
        Account *tail = *head;

        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = newAccount;
    }
}

/* Releases every account in the list. */
void freeAccounts(Account *head)
{
    while (head != NULL) {
        Account *nextAccount = head->next;
        free(head);
        head = nextAccount;
    }
}

int main(void)
{
    Account *head = NULL;
    int choice = 0;

    do {
        printf("\nMain menu:\n");
        printf("  1. Add account\n");
        printf("  2. Display all accounts\n");
        printf("  3. Find account\n");
        printf("  4. Change account\n");
        printf("  0. Quit program\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addAccount(&head);
                break;

            case 2:
                displayAllAccounts(head);
                break;

            case 3: {
                int accountNumber = 0;
                Account *account = NULL;

                printf("Enter the account number to find: ");
                scanf("%d", &accountNumber);
                account = findAccount(head, accountNumber);

                if (account != NULL) {
                    printf("Found account: ");
                    displayAccount(account);
                } else {
                    printf("Account not found.\n");
                }
                break;
            }

            case 4: {
                int accountNumber = 0;
                Account *account = NULL;

                printf("Enter the account number to find: ");
                scanf("%d", &accountNumber);
                account = findAccount(head, accountNumber);

                if (account != NULL) {
                    printf("Found account: ");
                    displayAccount(account);
                    printf("Now enter the new account information.\n");
                    inputAccount(account);
                } else {
                    printf("Account not found.\n");
                }
                break;
            }

            case 0:
                break;

            default:
                printf("Invalid choice.\n");
                break;
        }
    } while (choice != 0);

    freeAccounts(head);
    return 0;
}
