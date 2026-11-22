#include <stdio.h>

#define NAME_LENGTH 100

typedef struct {
    int accountNumber;
    char name[NAME_LENGTH];
    float balance;
} Account;

/* Adds 3 to a copy of the value and prints the copy. */
void addThreeByValue(int value)
{
    value = value + 3;
    printf("Inside the pass-by-value function: %d\n", value);
}

/* Adds 3 to the original value through its address and prints it. */
void addThreeByPointer(int *value)
{
    *value = *value + 3;
    printf("Inside the pass-by-pointer function: %d\n", *value);
}

/* Reads account information through a pointer to an Account. */
void inputAccount(Account *account)
{
    printf("Enter the account number: ");
    scanf("%d", &account->accountNumber);

    printf("Enter the name of the account: ");
    scanf(" %99[^\n]", account->name);

    printf("Enter the balance in the account: ");
    scanf("%f", &account->balance);
}

/* Displays account information through a pointer to an Account. */
void displayAccount(const Account *account)
{
    /*The %.2f formats the the balance to the second decimal point*/
    printf("\nAccount information: number %d name %s balance $%.2f\n",
           account->accountNumber, account->name, account->balance);
}

int main(void)
{
    int number = 0;
    Account account;

    printf("Pointer parameter demonstration\n");
    printf("Enter an integer: ");
    scanf("%d", &number);

    addThreeByValue(number);
    printf("After the pass-by-value function, the original value is: %d\n",
           number);

    addThreeByPointer(&number);
    printf("After the pass-by-pointer function, the original value is: %d\n",
           number);

    printf("\nBank account information\n");
    inputAccount(&account);
    displayAccount(&account);

    return 0;
}
