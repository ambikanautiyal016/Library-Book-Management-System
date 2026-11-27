#include <stdio.h>
#include <string.h>

#define TOTAL_BOOKS 10
#define TITLE_LEN 100

// Define the structure to represent a single book
struct Book {
    int id;
    char title[TITLE_LEN];
    int isIssued; // 0 = Available, 1 = Issued
};

// Function prototypes
void displayBooks(const struct Book library[], int size);
int findBookIndexById(const struct Book library[], int size, int targetId);
void searchBook(const struct Book library[], int size);
void issueBook(struct Book library[], int size);
void returnBook(struct Book library[], int size);

int main() {
    // Pre-populating at least 10 books as requested
    struct Book library[TOTAL_BOOKS] = {
        {101, "Dork Diaries", 0},
        {102, "The Blood Twins", 0},
        {103, "When Sakura Blooms", 0},
        {104, "Divine Rivals", 0},
        {105, "Belongings", 0},
        {106, "Harry Potter", 0},
        {107, "The Art of Living Alone", 0},
        {108, "Atomic Habits", 0},
        {109, "The Diary of a Young Girl", 0},
        {110, "Sisters of Sword and Song", 0}
    };

    int choice;

    do {
        printf("\n=========================================\n");
        printf("     LIBRARY BOOK MANAGEMENT SYSTEM      \n");
        printf("=========================================\n");
        printf("1. Display All Books\n");
        printf("2. Search Book by ID\n");
        printf("3. Issue a Book\n");
        printf("4. Return a Book\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        
        if (scanf("%d", &choice) != 1) {
            printf("\n[Error] Invalid input. Please enter a valid number.\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        switch (choice) {
            case 1:
                displayBooks(library, TOTAL_BOOKS);
                break;
            case 2:
                searchBook(library, TOTAL_BOOKS);
                break;
            case 3:
                issueBook(library, TOTAL_BOOKS);
                break;
            case 4:
                returnBook(library, TOTAL_BOOKS);
                break;
            case 5:
                printf("\nExiting the system. Happy reading!\n");
                break;
            default:
                printf("\n[Error] Invalid choice! Please select an option between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}

// Display all books in tabular format
void displayBooks(const struct Book library[], int size) {
    printf("\n----------------------------------------------------------------------------------\n");
    printf("%-8s %-55s %-12s\n", "Book ID", "Book Title", "Status");
    printf("----------------------------------------------------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-8d %-55s %-12s\n", 
               library[i].id, 
               library[i].title, 
               library[i].isIssued ? "Issued" : "Available");
    }
    printf("----------------------------------------------------------------------------------\n");
}

// Helper function to locate a book by its ID using linear search
int findBookIndexById(const struct Book library[], int size, int targetId) {
    for (int i = 0; i < size; i++) {
        if (library[i].id == targetId) {
            return i; // Return array index if found
        }
    }
    return -1; // Return -1 if not found
}

// Search and display details for a single book
void searchBook(const struct Book library[], int size) {
    int targetId;
    printf("\nEnter Book ID to search: ");
    scanf("%d", &targetId);

    int index = findBookIndexById(library, size, targetId);
    if (index != -1) {
        printf("\n[Result] Book Found:\n");
        printf("  - ID:     %d\n", library[index].id);
        printf("  - Title:  %s\n", library[index].title);
        printf("  - Status: %s\n", library[index].isIssued ? "Issued" : "Available");
    } else {
        printf("\n[Result] Book with ID %d was not found in the library.\n", targetId);
    }
}

// Issue a book and guard against re-issuing
void issueBook(struct Book library[], int size) {
    int targetId;
    printf("\nEnter Book ID to issue: ");
    scanf("%d", &targetId);

    int index = findBookIndexById(library, size, targetId);
    if (index == -1) {
        printf("\n[Error] Book ID %d does not exist.\n", targetId);
        return;
    }

    if (library[index].isIssued == 1) {
        printf("\n[Denied] Book \"%s\" (ID: %d) is ALREADY issued and unavailable!\n", 
               library[index].title, library[index].id);
    } else {
        library[index].isIssued = 1;
        printf("\n[Success] Book \"%s\" (ID: %d) has been issued successfully.\n", 
               library[index].title, library[index].id);
    }
}

// Return an issued book
void returnBook(struct Book library[], int size) {
    int targetId;
    printf("\nEnter Book ID to return: ");
    scanf("%d", &targetId);

    int index = findBookIndexById(library, size, targetId);
    if (index == -1) {
        printf("\n[Error] Book ID %d does not exist.\n", targetId);
        return;
    }

    if (library[index].isIssued == 0) {
        printf("\n[Notice] Book \"%s\" (ID: %d) is ALREADY in the library (not issued).\n", 
               library[index].title, library[index].id);
    } else {        library[index].isIssued = 0;
        printf("\n[Success] Book \"%s\" (ID: %d) has been returned successfully.\n", 
               library[index].title, library[index].id);
    }
}

