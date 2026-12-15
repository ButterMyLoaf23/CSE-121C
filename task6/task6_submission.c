#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 80
#define FILE_NAME "reading_list.txt"

/* this struct holds the book's title and author. typedef lets me call that type book.*/
typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

/* Reads a line with spaces. Returns 0 at the End. */
static int readLine(const char *prompt, char *text, int textSize)
{
    while (1) {
        /* size_t is the same as %zu it is an unsigned whole number value */
        size_t length;

        /* %s prints the prompt as a string. */
        printf("%s", prompt);
        if (fgets(text, textSize, stdin) == NULL) {
            return 0;
        }

        length = strcspn(text, "\n");
        if (text[length] == '\n') {
            text[length] = '\0';
        } else {
            int nextCharacter = getchar();

            /* Skip the rest if the line is too long. */
            if (nextCharacter != '\n' && nextCharacter != EOF) {
                while (nextCharacter != '\n' && nextCharacter != EOF) {
                    nextCharacter = getchar();
                }
                printf("Please enter a shorter response.\n");
                continue;
            }
        }
        /* This rejects a blank title or author. It also accounts for any title that may have "|" in it so it gets added properly.*/
        if (text[0] != '\0' && strchr(text, '|') == NULL) {
            return 1;
        }
        printf("Please enter a response without the '|' character.\n");
    }
}

/* Asks for the title and author. */
static int inputBook(Book *book)
{
    return readLine("Title: ", book->title, sizeof book->title) &&
           readLine("Author: ", book->author, sizeof book->author);
}

/* Compares two titles for qsort. */
static int compareBookTitles(const void *first, const void *second)
{
    const Book *firstBook = first;
    const Book *secondBook = second;

    return strcmp(firstBook->title, secondBook->title);
}

/* Shows books that match by title or author. */
static void displayBooks(const Book books[], size_t bookCount, const char *searchText)
{
    size_t bookIndex;
    size_t matchCount = 0;

    if (bookCount == 0) {
        printf("Your reading list is empty.\n");
        return;
    }

    for (bookIndex = 0; bookIndex < bookCount; bookIndex++) {
        const Book *currentBook = &books[bookIndex];

        if (strstr(currentBook->title, searchText) != NULL ||
            strstr(currentBook->author, searchText) != NULL) {
            matchCount++;
            /* %zu prints the book number as an unsigned whole number. */
            printf("%zu. %s by %s\n", matchCount, currentBook->title, currentBook->author);
        }
    }

    if (matchCount == 0) {
        printf("No matching books found.\n");
    }
}

/* Loads the saved books. */
static size_t loadBooks(Book books[])
{
    FILE *file = fopen(FILE_NAME, "r");
    char line[200];
    size_t bookCount = 0;

    if (file == NULL) {
        return 0;
    }
    /* fgets reads the line of text from an input source. the input source would be your keyboard. */
    while (bookCount < MAX_BOOKS && fgets(line, sizeof line, file) != NULL) {
        Book *currentBook = &books[bookCount];

        /* This splits the title and author. */
        if (sscanf(line, "%99[^|]|%79[^\n]", currentBook->title,
                   currentBook->author) == 2) {
            bookCount++;
        }
    }

    fclose(file);
    return bookCount;
}

/* Saves one book per line. */
static int saveBooks(const Book books[], size_t bookCount)
{
    FILE *file = fopen(FILE_NAME, "w");
    size_t bookIndex;

    if (file == NULL) {
        perror("Could not open the reading list");
        return 0;
    }

    for (bookIndex = 0; bookIndex < bookCount; bookIndex++) {
        if (fprintf(file, "%s|%s\n", books[bookIndex].title, books[bookIndex].author) < 0) {
            perror("Could not write the reading list");
            fclose(file);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        perror("Could not finish saving the reading list");
        return 0;
    }

    printf("Reading list saved to %s.\n", FILE_NAME);
    return 1;
}

int main(void)
{
    Book books[MAX_BOOKS];
    size_t bookCount = loadBooks(books);
    char choice[8];
    char searchText[TITLE_LENGTH];

    qsort(books, bookCount, sizeof(Book), compareBookTitles);

    while (1) {
        printf("\n=== Reading List ===\n");
        printf("1. Add a book\n");
        printf("2. List books by title\n");
        printf("3. Find a book\n");
        printf("0. Save and quit\n");

        if (!readLine("Choose an option: ", choice, sizeof choice)) {
            return EXIT_SUCCESS;
        }

        if (choice[1] != '\0') {
            printf("Enter a number from 0 to 3.\n");
            continue;
        }

        switch (choice[0]) {
            case '1':
                if (bookCount == MAX_BOOKS) {
                    /* %d prints the book limit as an int. */
                    printf("The reading list can hold up to %d books.\n", MAX_BOOKS);
                } else if (inputBook(&books[bookCount])) {
                    bookCount++;
                    qsort(books, bookCount, sizeof(Book), compareBookTitles);
                    printf("Book added.\n");
                }
                break;

            case '2':
                /* Pass an empty string to show all books. */
                displayBooks(books, bookCount, "");
                break;

            case '3':
                if (readLine("Search by title or author: ",
                             searchText, sizeof searchText)) {
                    displayBooks(books, bookCount, searchText);
                }
                break;

            case '0':
                if (saveBooks(books, bookCount)) {
                    return EXIT_SUCCESS;
                }
                return EXIT_FAILURE;

            default:
                printf("Enter a number from 0 to 3.\n");
                break;
        }
    }
}
