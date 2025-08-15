#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100
#define MAX_STRING 100

typedef struct {
    char title[MAX_STRING];
    char author[MAX_STRING];
    char isbn[20];
    int isAvailable; // 1 for available, 0 for checked out
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int bookCount;
} Library;

// Function prototypes
void initializeLibrary(Library *lib);
void addBook(Library *lib);
void displayAllBooks(Library *lib);
void searchBook(Library *lib);
void checkoutBook(Library *lib);
void returnBook(Library *lib);
void displayMenu();

int main() {
    Library library;
    int choice;
    
    initializeLibrary(&library);
    
    printf("Library Management System\n");
    
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addBook(&library);
                break;
            case 2:
                searchBook(&library);
                break;
            case 3:
                checkoutBook(&library);
                break;
            case 4:
                returnBook(&library);
                break;
            case 5:
                displayAllBooks(&library);
                break;
            case 6:
                printf("Thank you for using the Library Management System\n");
                break;
            default:
                printf("Invalid choice, Please try again.\n");
        }
    } while(choice != 6);
    
    return 0;
}

void initializeLibrary(Library *lib) {
    lib->bookCount = 0;
    
    // Add some sample books
    strcpy(lib->books[0].title, "The C Programming Language");
    strcpy(lib->books[0].author, "Brian Kernighan");
    strcpy(lib->books[0].isbn, "978-0131103627");
    lib->books[0].isAvailable = 1;
    
    strcpy(lib->books[1].title, "Data Structures and Algorithms");
    strcpy(lib->books[1].author, "Robert Sedgewick");
    strcpy(lib->books[1].isbn, "978-0321573513");
    lib->books[1].isAvailable = 1;
    
    strcpy(lib->books[2].title, "Computer Networks");
    strcpy(lib->books[2].author, "Andrew Tanenbaum");
    strcpy(lib->books[2].isbn, "978-0132126953");
    lib->books[2].isAvailable = 0;
    
    lib->bookCount = 3;
}

void displayMenu() {
    printf("Library Menu \n");
    printf("1. Add Book\n");
    printf("2. Search Book\n");
    printf("3. Checkout Book\n");
    printf("4. Return Book\n");
    printf("5. Display All Books\n");
    printf("6. Exit\n");
}

void addBook(Library *lib) {
    if(lib->bookCount >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    
    printf("Enter book details:\n");
    printf("Title: ");
    getchar(); // consume newline
    fgets(lib->books[lib->bookCount].title, MAX_STRING, stdin);
    lib->books[lib->bookCount].title[strcspn(lib->books[lib->bookCount].title, "\n")] = '\0';
    
    printf("Author: ");
    fgets(lib->books[lib->bookCount].author, MAX_STRING, stdin);
    lib->books[lib->bookCount].author[strcspn(lib->books[lib->bookCount].author, "\n")] = '\0';
    
    printf("ISBN: ");
    fgets(lib->books[lib->bookCount].isbn, 20, stdin);
    lib->books[lib->bookCount].isbn[strcspn(lib->books[lib->bookCount].isbn, "\n")] = '\0';
    
    lib->books[lib->bookCount].isAvailable = 1;
    lib->bookCount++;
    
    printf("Book added successfully\n");
}

void searchBook(Library *lib) {
    char searchTerm[MAX_STRING];
    int found = 0;
    
    printf("Enter book title or author to search: ");
    getchar(); // consume newline
    fgets(searchTerm, MAX_STRING, stdin);
    searchTerm[strcspn(searchTerm, "\n")] = '\0';
    
    printf("\nSearch Results:\n");
    printf("%-30s %-20s %-15s %-10s\n", "Title", "Author", "ISBN", "Status");
    printf("%-30s %-20s %-15s %-10s\n", "-----", "------", "----", "------");
    
    for(int i = 0; i < lib->bookCount; i++) {
        if(strstr(lib->books[i].title, searchTerm) || strstr(lib->books[i].author, searchTerm)) {
            printf("%-30s %-20s %-15s %-10s\n", 
                   lib->books[i].title, 
                   lib->books[i].author, 
                   lib->books[i].isbn,
                   lib->books[i].isAvailable ? "Available" : "Checked Out");
            found = 1;
        }
    }
    
    if(!found) {
        printf("No books found matching your search.\n");
    }
}

void checkoutBook(Library *lib) {
    char isbn[20];
    int found = 0;
    
    printf("Enter ISBN of book to checkout: ");
    getchar(); // consume newline
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';
    
    for(int i = 0; i < lib->bookCount; i++) {
        if(strcmp(lib->books[i].isbn, isbn) == 0) {
            found = 1;
            if(lib->books[i].isAvailable) {
                lib->books[i].isAvailable = 0;
                printf("Book '%s' checked out successfully\n", lib->books[i].title);
            } else {
                printf("Book '%s' is already checked out\n", lib->books[i].title);
            }
            break;
        }
    }
    
    if(!found) {
        printf("Book with ISBN '%s' not found\n", isbn);
    }
}

void returnBook(Library *lib) {
    char isbn[20];
    int found = 0;
    
    printf("Enter ISBN of book to return: ");
    getchar(); // consume newline
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';
    
    for(int i = 0; i < lib->bookCount; i++) {
        if(strcmp(lib->books[i].isbn, isbn) == 0) {
            found = 1;
            if(!lib->books[i].isAvailable) {
                lib->books[i].isAvailable = 1;
                printf("Book '%s' returned successfully\n", lib->books[i].title);
            } else {
                printf("Book '%s' is already available\n", lib->books[i].title);
            }
            break;
        }
    }
    
    if(!found) {
        printf("Book with ISBN '%s' not found!\n", isbn);
    }
}

void displayAllBooks(Library *lib) {
    if(lib->bookCount == 0) {
        printf("No books in the library.\n");
        return;
    }
    
    printf("\n=== All Books in Library ===\n");
    printf("%-30s %-20s %-15s %-10s\n", "Title", "Author", "ISBN", "Status");
    printf("%-30s %-20s %-15s %-10s\n", "-----", "------", "----", "------");
    
    for(int i = 0; i < lib->bookCount; i++) {
        printf("%-30s %-20s %-15s %-10s\n", 
               lib->books[i].title, 
               lib->books[i].author, 
               lib->books[i].isbn,
               lib->books[i].isAvailable ? "Available" : "Checked Out");
    }
}