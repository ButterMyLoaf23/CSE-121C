#include <stdio.h>
#include <stdlib.h>

#define NAME_LENGTH 100
#define ACCOUNT_COUNT 3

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

    printf("Enter the name of the account: ");
    scanf(" %99[^\n]", account->name);

    printf("Enter the balance in the account: ");
    scanf("%f", &account->balance);
}

/* Displays what is stored in one account. */
void displayAccount(const Account *account)
{
    printf("Account information: number %d name %s balance $%.2f\n",
           account->accountNumber, account->name, account->balance);
}

/* Go through all the accounts displays each account in the list. */
void displayAllAccounts(const Account *firstAccount)
{
    const Account *currentAccount = firstAccount;

    while (currentAccount != NULL) {
        displayAccount(currentAccount);
        currentAccount = currentAccount->next;
    }
}

int main(void)
{
    Account *firstAccount = malloc(sizeof *firstAccount);
    Account *secondAccount = malloc(sizeof *secondAccount);
    Account *thirdAccount = malloc(sizeof *thirdAccount);

    /* Stop if there is an error with the accounts */
    if (firstAccount == NULL || secondAccount == NULL || thirdAccount == NULL) {
        free(firstAccount);
        free(secondAccount);
        free(thirdAccount);
        fprintf(stderr, "Unable to allocate memory for the accounts.\n");
        return 1;
    }

    /* Ask the user to enter the values for each account. */
    printf("Enter information for account 1.\n");
    inputAccount(firstAccount);

    printf("\nEnter information for account 2.\n");
    inputAccount(secondAccount);

    printf("\nEnter information for account 3.\n");
    inputAccount(thirdAccount);

    /* Link the three accounts together and make the third accounts as the end. */
    firstAccount->next = secondAccount;
    secondAccount->next = thirdAccount;
    thirdAccount->next = NULL;

    printf("\nAll account information:\n");
    displayAllAccounts(firstAccount);

    /* Release the records when it is finished. */
    free(firstAccount);
    free(secondAccount);
    free(thirdAccount);

    return 0;
}
