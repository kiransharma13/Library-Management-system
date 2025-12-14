#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Book {
    int id;
    char title[50];
    char author[50];
    int available;
    struct Book* next;
} Book;

Book* head = NULL; 
// Function to add a new book
void addBook(int id, char title[], char author[]) {
    Book* newBook = (Book*)malloc(sizeof(Book));
    newBook->id = id;
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->available = 1;
    newBook->next = head;
    head = newBook;
    printf("Book added successfully!\n");
}

// Function to display all books
void displayBooks() {
    Book* temp = head;
    if (temp == NULL) {
        printf("No books in the library.\n");
        return;
    }
    printf("\nBooks in Library:\n");
    while (temp != NULL) {
        printf("ID: %d | Title: %s | Author: %s | Status: %s\n",
               temp->id, temp->title, temp->author,
               temp->available ? "Available" : "Issued");
        temp = temp->next;
    }
}

// Function to search for a book
Book* searchBook(int id) {
    Book* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

// Function to delete a book
void deleteBook(int id) {
    Book *temp = head, *prev = NULL;
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Book not found!\n");
        return;
    }
    if (prev == NULL) head = temp->next;
    else prev->next = temp->next;
    free(temp);
    printf("Book deleted successfully!\n");
}

// Function to issue a book
void issueBook(int id) {
    Book* book = searchBook(id);
    if (book == NULL) {
        printf("Book not found!\n");
        return;
    }
    if (!book->available) {
        printf("Book already issued!\n");
        return;
    }
    book->available = 0;
    printf("Book issued successfully!\n");
}

// Function to return a book
void returnBook(int id) {
    Book* book = searchBook(id);
    if (book == NULL) {
        printf("Book not found!\n");
        return;
    }
    if (book->available) {
        printf("This book was not issued!\n");
        return;
    }
    book->available = 1;
    printf("Book returned successfully!\n");
}

int main() {
    int choice, id;
    char title[50], author[50];

    while (1) {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Delete Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Book ID: ");
                scanf("%d", &id);
                printf("Enter Book Title: ");
                scanf(" %[^\n]", title);
                printf("Enter Author Name: ");
                scanf(" %[^\n]", author);
                addBook(id, title, author);
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                printf("Enter Book ID to delete: ");
                scanf("%d", &id);
                deleteBook(id);
                break;
            case 4:
                printf("Enter Book ID to issue: ");
                scanf("%d", &id);
                issueBook(id);
                break;
            case 5:
                printf("Enter Book ID to return: ");
                scanf("%d", &id);
                returnBook(id);
                break;
            case 0:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
