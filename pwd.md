# Book Management System - Detailed Implementation Plan

## Project Overview
This project involves developing a Book Management System with both user and staff interfaces. The system will manage book borrowing, returning, reservations, and evaluations using various data structures across five interconnected modules:

1. **Module 1**: Implemented with Singly Linked List and Doubly Circular Linked List
2. **Module 2**: Implemented with Singly Circular Linked List and Stack
3. **Module 3**: Implemented with Queue
4. **Module 4**: Implemented with Tree
5. **Module 5**: Implemented with Hash Table

## System Structure

### Main Menu Structure
```
+-----------------------+
|       Main Menu       |
+-----------------------+
| 1. Staff Login        |
| 2. User Login         |
| 3. Exit               |
+-----------------------+
```

## Detailed Data Structures & Implementation Requirements

### Book Class Definition
Create a comprehensive Book class with the following attributes:
```cpp
class Book {
private:
    int id;                 // Unique identifier
    string title;           // Book title
    string author;          // Author name
    int pageCount;          // Number of pages
    int publicationYear;    // Year published
    bool isDamaged;         // Damage status
    string damageNotes;     // Notes about damage
    string publisher;       // Publishing house
    bool isLocal;           // Local or foreign publisher
    string language;        // Book language (Turkish or English)
    string category;        // Book category/genre
    bool isAvailable;       // Available for borrowing
    time_t addedDate;       // Date added to library
    
    // For borrowed books
    time_t borrowDate;      // When the book was borrowed
    time_t returnDate;      // When the book was returned
    string borrowerId;      // ID of user who borrowed
    int rating;             // Rating (1-5) if rated

public:
    // Constructor & appropriate getters/setters
    // Methods for borrowing, returning, etc.
};
```

### Module 1: Singly Linked List & Doubly Circular Linked List

#### Staff Interface (Singly Linked List)
```cpp
class BookNode {
public:
    Book data;
    BookNode* next;
    // Constructor
};

class BookLinkedList {
private:
    BookNode* head;
    int size;
    
public:
    // Constructor & Destructor
    void addBook(Book newBook);
    void editBookByTitle(string title, Book updatedBook);
    bool removeBookById(int id);
    void displayAllBooksWithTimestamps();
    Book* searchBookById(int id);
    int getTotalBookCount();
    void sortBooksByPageCount(); // Sort from smallest to largest
    void listOldestFiveBooks();  // Based on publication year
    void addDamageNoteToBook(int id, string damageNote);
    void listDamagedBooks();
};
```

#### User Interface (Doubly Circular Linked List)
```cpp
class CommentNode {
public:
    int bookId;
    string comment;
    CommentNode* next;
    CommentNode* prev;
    // Constructor
};

class UserBookNode {
public:
    Book data;
    bool hasRead;
    UserBookNode* next;
    UserBookNode* prev;
    // Constructor
};

class DoublyCircularList {
private:
    CommentNode* commentHead;
    UserBookNode* collectionHead;
    
public:
    // Constructor & Destructor
    void addCommentToBook(int bookId, string comment);
    void displayCommentsForBook(int bookId);
    void createUserCollection(); // User can only create one collection
    void addBookToCollection(Book book);
    void updateReadStatus(int bookId, bool hasRead);
    bool removeBookFromCollection(int bookId);
    void displayUserCollection();
};
```

### Module 2: Singly Circular Linked List & Stack

#### Staff Interface (Singly Circular Linked List)
```cpp
class CircularBookNode {
public:
    Book data;
    CircularBookNode* next;
    // Constructor
};

class CircularLinkedList {
private:
    CircularBookNode* head;
    
public:
    // Constructor & Destructor
    void transferFromStack(BookStack& stack); // Transfer from stack to circular list
    void generateBorrowedBooksReport(); // Show borrow time, return time
    void generateReturnedBooksReport(); // Show borrow time, return time
    void listAvailableBooks(); // Books not borrowed
};
```

#### User Interface (Stack)
```cpp
class BookStackNode {
public:
    Book data;
    BookStackNode* next;
    // Constructor
};

class BookStack {
private:
    BookStackNode* top;
    
public:
    // Constructor & Destructor
    void push(Book book);
    Book pop();
    Book peek();
    bool isEmpty();
    
    void borrowBook(int bookId, string userId);
    void listBorrowedBooks();
    void returnBook(int bookId);
    void listReturnedBooks();
};
```

### Module 3: Queue

#### Staff Interface (Queue)
```cpp
class RequestQueueNode {
public:
    int requestId;
    Book requestedBook;
    int priority;
    RequestQueueNode* next;
    // Constructor
};

class RequestQueue {
private:
    RequestQueueNode* front;
    RequestQueueNode* rear;
    
public:
    // Constructor & Destructor
    void enqueue(Book requestedBook, int priority = 0);
    Book dequeue();
    bool isEmpty();
    
    void fulfillBookRequest(int requestId); // Add book to singly linked list when fulfilled
};
```

#### User Interface (Queue)
```cpp
class UserRequestQueue {
private:
    RequestQueueNode* front;
    RequestQueueNode* rear;
    
public:
    // Constructor & Destructor
    void requestBook(Book bookDetails); // Request book not in library
    void displayAllRequests();
    void requestAcademicBook(Book bookDetails); // Higher priority requests
};
```

### Module 4: Tree

#### Book Tree Implementation
```cpp
class BookTreeNode {
public:
    Book data;
    BookTreeNode* left;
    BookTreeNode* right;
    // Constructor
};

class BookTree {
private:
    BookTreeNode* root;
    
    // Helper methods
    void insertNode(BookTreeNode*& node, Book book);
    void inOrderTraversal(BookTreeNode* node);
    
public:
    // Constructor & Destructor
    void insert(Book book);
    
    // Staff Interface Methods
    void reportBorrowDuration(int threshold = 30); // Books borrowed less/more than 30 days
    void reportByPublicationYear(int year = 1950); // Books published before/after 1950
    void reportOldBooksLongBorrowDuration(int year = 1950, int days = 30);
    
    // User Interface Methods
    void filterByPublisher(bool isLocal); // Filter by local/foreign publisher
    void filterByLanguage(string language); // Filter by language (English/Turkish)
    void filterByPageCount(int threshold = 1000); // Books with pages less/more than 1000
};
```

### Module 5: Hash Table

#### Book Hash Table Implementation
```cpp
const int TABLE_SIZE = 100; // Size of hash table

class HashNode {
public:
    int key; // Book ID
    Book book;
    int rating;
    HashNode* next; // For collision handling
    // Constructor
};

class HashTable {
private:
    HashNode* table[TABLE_SIZE];
    
    // Hash function
    int hashFunction(int key);
    
public:
    // Constructor & Destructor
    void insert(int key, Book book);
    Book* search(int key);
    bool remove(int key);
    
    // Staff Interface Methods
    void listHighlyRatedBooks(float threshold = 4.0); // Books rated 4 or higher
    
    // User Interface Methods
    void addBookRating(int bookId, int rating);
    void listBookRatings();
    void recommendSimilarBooks(int bookId); // Based on category
};
```

## Module Integration

### Main Program Structure
```cpp
int main() {
    // Initialize data structures
    BookLinkedList bookList;
    DoublyCircularList userList;
    BookStack borrowStack;
    CircularLinkedList reportList;
    RequestQueue requestQueue;
    BookTree bookTree;
    HashTable ratingTable;
    
    int choice = 0;
    
    do {
        // Display main menu
        cout << "\n+----------------------+\n";
        cout << "|      Main Menu       |\n";
        cout << "+----------------------+\n";
        cout << "| 1. Staff Login       |\n";
        cout << "| 2. User Login        |\n";
        cout << "| 3. Exit              |\n";
        cout << "+----------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                staffMenu(bookList, reportList, requestQueue, bookTree, ratingTable);
                break;
            case 2:
                userMenu(userList, borrowStack, requestQueue, bookTree, ratingTable);
                break;
            case 3:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 3);
    
    return 0;
}
```

### Staff Menu Function
```cpp
void staffMenu(BookLinkedList& bookList, CircularLinkedList& reportList, 
               RequestQueue& requestQueue, BookTree& bookTree, HashTable& ratingTable) {
    int choice = 0;
    
    do {
        // Display staff menu with all modules
        cout << "\n+------------------------------------+\n";
        cout << "|           Staff Menu               |\n";
        cout << "+------------------------------------+\n";
        cout << "| 1. Book Management (Singly LL)     |\n";
        cout << "| 2. Reports (Circular LL)           |\n";
        cout << "| 3. Request Management (Queue)      |\n";
        cout << "| 4. Analytics (Tree)                |\n";
        cout << "| 5. Ratings (Hash)                  |\n";
        cout << "| 6. Return to Main Menu             |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                bookManagementMenu(bookList);
                break;
            case 2:
                reportsMenu(reportList);
                break;
            case 3:
                requestManagementMenu(requestQueue, bookList);
                break;
            case 4:
                analyticsMenu(bookTree);
                break;
            case 5:
                ratingsMenu(ratingTable);
                break;
            case 6:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);
}
```

### User Menu Function
```cpp
void userMenu(DoublyCircularList& userList, BookStack& borrowStack, 
              UserRequestQueue& requestQueue, BookTree& bookTree, HashTable& ratingTable) {
    int choice = 0;
    
    do {
        // Display user menu with all modules
        cout << "\n+------------------------------------+\n";
        cout << "|           User Menu                |\n";
        cout << "+------------------------------------+\n";
        cout << "| 1. Book Comments & Collection      |\n";
        cout << "| 2. Borrow & Return                 |\n";
        cout << "| 3. Book Requests                   |\n";
        cout << "| 4. Book Filters                    |\n";
        cout << "| 5. Ratings & Recommendations       |\n";
        cout << "| 6. Return to Main Menu             |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                commentsAndCollectionMenu(userList);
                break;
            case 2:
                borrowAndReturnMenu(borrowStack);
                break;
            case 3:
                requestsMenu(requestQueue);
                break;
            case 4:
                filtersMenu(bookTree);
                break;
            case 5:
                ratingsAndRecommendationsMenu(ratingTable);
                break;
            case 6:
                cout << "Returning to main menu...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);
}
```

## Sub-Menus Implementation

### Book Management Menu (Module 1 - Staff)
```cpp
void bookManagementMenu(BookLinkedList& bookList) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Book Management (Singly LL)        |\n";
        cout << "+------------------------------------+\n";
        cout << "| 1.1. Add Book                      |\n";
        cout << "| 1.2. Edit Book by Title            |\n";
        cout << "| 1.3. Delete Book by ID             |\n";
        cout << "| 1.4. List All Books with Timestamps|\n";
        cout << "| 1.5. Search Book by ID             |\n";
        cout << "| 1.6. Get Total Book Count          |\n";
        cout << "| 1.7. Sort Books by Page Count      |\n";
        cout << "| 1.8. List 5 Oldest Books           |\n";
        cout << "| 1.9. Add Damage Note to a Book     |\n";
        cout << "| 1.10. List Damaged Books           |\n";
        cout << "| 1.11. Return to Staff Menu         |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 11);
}
```

### Comments and Collection Menu (Module 1 - User)
```cpp
void commentsAndCollectionMenu(DoublyCircularList& userList) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Comments & Collection (Doubly CLL) |\n";
        cout << "+------------------------------------+\n";
        cout << "| 2.1. Add Comment to Book           |\n";
        cout << "| 2.2. View Comments for Book        |\n";
        cout << "| 2.3. Create Collection             |\n";
        cout << "| 2.4. Add Book to Collection        |\n";
        cout << "| 2.5. Update Read Status            |\n";
        cout << "| 2.6. Remove Book from Collection   |\n";
        cout << "| 2.7. View Collection               |\n";
        cout << "| 2.8. Return to User Menu           |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 8);
}
```

### Reports Menu (Module 2 - Staff)
```cpp
void reportsMenu(CircularLinkedList& reportList) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Reports (Circular LL)              |\n";
        cout << "+------------------------------------+\n";
        cout << "| 2.1. Generate Borrowed Books Report|\n";
        cout << "| 2.2. Generate Returned Books Report|\n";
        cout << "| 2.3. List Available Books          |\n";
        cout << "| 2.4. Return to Staff Menu          |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 4);
}
```

### Borrow and Return Menu (Module 2 - User)
```cpp
void borrowAndReturnMenu(BookStack& borrowStack) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Borrow & Return (Stack)            |\n";
        cout << "+------------------------------------+\n";
        cout << "| 2.1. Borrow Book                   |\n";
        cout << "| 2.2. List Borrowed Books           |\n";
        cout << "| 2.3. Return Book                   |\n";
        cout << "| 2.4. List Returned Books           |\n";
        cout << "| 2.5. Return to User Menu           |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 5);
}
```

### Request Management Menu (Module 3 - Staff)
```cpp
void requestManagementMenu(RequestQueue& requestQueue, BookLinkedList& bookList) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Request Management (Queue)         |\n";
        cout << "+------------------------------------+\n";
        cout << "| 1.1. Fulfill Book Request          |\n";
        cout << "| 1.2. Return to Staff Menu          |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 2);
}
```

### Book Requests Menu (Module 3 - User)
```cpp
void requestsMenu(UserRequestQueue& requestQueue) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Book Requests (Queue)              |\n";
        cout << "+------------------------------------+\n";
        cout << "| 2.1. Request Book                  |\n";
        cout << "| 2.2. View All Requests             |\n";
        cout << "| 2.3. Request Academic Book         |\n";
        cout << "| 2.4. Return to User Menu           |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 4);
}
```

### Analytics Menu (Module 4 - Staff)
```cpp
void analyticsMenu(BookTree& bookTree) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Analytics (Tree)                   |\n";
        cout << "+------------------------------------+\n";
        cout << "| 1.1. Report on Borrow Duration     |\n";
        cout << "| 1.2. Report by Publication Year    |\n";
        cout << "| 1.3. Report on Old Books with Long |\n";
        cout << "|     Borrow Duration                |\n";
        cout << "| 1.4. Return to Staff Menu          |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 4);
}
```

### Filters Menu (Module 4 - User)
```cpp
void filtersMenu(BookTree& bookTree) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Book Filters (Tree)                |\n";
        cout << "+------------------------------------+\n";
        cout << "| 2.1. Filter by Publisher           |\n";
        cout << "| 2.2. Filter by Language            |\n";
        cout << "| 2.3. Filter by Page Count          |\n";
        cout << "| 2.4. Return to User Menu           |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 4);
}
```

### Ratings Menu (Module 5 - Staff)
```cpp
void ratingsMenu(HashTable& ratingTable) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Ratings (Hash)                     |\n";
        cout << "+------------------------------------+\n";
        cout << "| 1.1. List Highly Rated Books       |\n";
        cout << "| 1.2. Return to Staff Menu          |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 2);
}
```

### Ratings and Recommendations Menu (Module 5 - User)
```cpp
void ratingsAndRecommendationsMenu(HashTable& ratingTable) {
    int choice = 0;
    
    do {
        cout << "\n+------------------------------------+\n";
        cout << "| Ratings & Recommendations (Hash)   |\n";
        cout << "+------------------------------------+\n";
        cout << "| 2.1. Get Book Recommendations      |\n";
        cout << "| 2.2. Rate a Book                   |\n";
        cout << "| 2.3. Return to User Menu           |\n";
        cout << "+------------------------------------+\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Implement all corresponding functions
        // ...
    } while (choice != 3);
}
```

## Implementation Details for Each Module

### Module 1 Implementation Notes

1. **Book Addition**: When adding a book, generate a unique ID and store the current timestamp.
2. **Book Editing**: Allow updating all fields except ID and timestamps.
3. **Book Deletion**: Remove book from the list completely based on ID.
4. **Book Search**: Implement efficient search by ID.
5. **Book Sorting**: Implement sorting algorithm for page count (e.g., bubble sort).
6. **Oldest Books**: Track publication year and efficiently retrieve 5 oldest books.
7. **Damage Notes**: Track damage status and notes in a structured way.
8. **User Comments**: Each book can have multiple comments; store and retrieve them efficiently.
9. **User Collection**: Implement a personal collection with read/unread status for each user.

### Module 2 Implementation Notes

1. **Stack for Borrowed Books**: Push books onto stack when borrowed, pop when returned.
2. **Circular List Reports**: Transfer from stack to circular list for reporting purposes.
3. **Borrowed/Returned Reports**: Track timestamps for both borrowing and returning.
4. **Available Books**: Track which books are currently available for borrowing.

### Module 3 Implementation Notes

1. **Queue Priority**: Implement priority for academic requests (higher priority).
2. **Request Fulfillment**: When fulfilled, transfer book from queue to the main library (linked list).
3. **Request Display**: Show all pending requests in order they'll be fulfilled.

### Module 4 Implementation Notes

1. **Tree Structure**: Use book ID or another appropriate field as the key for the binary tree.
2. **Filtering Functions**: Implement efficient filtering by publication year, borrow duration, publisher, language, and page count.
3. **Combined Filtering**: Allow combining multiple filters for more refined searches.

### Module 5 Implementation Notes

1. **Hash Function**: Design a good hash function to minimize collisions.
2. **Collision Handling**: Implement chaining or open addressing for collision resolution.
3. **Rating System**: Store and calculate average ratings efficiently.
4. **Recommendation System**: Based on book categories or other attributes, recommend similar books.

## Data Flow Between Modules

1. **Module 1 to Module 2**: Books added in Module 1 (Linked List) can be borrowed in Module 2 (Stack).
2. **Module 2 to Module 4**: Borrowed books (Stack) are transferred to Tree for analytics.
3. **Module 2 to Module 5**: Borrowed books (Stack) are transferred to Hash Table for ratings.
4. **Module 3 to Module 1**: Fulfilled book requests from Queue are added to the main library (Linked List).

## Error Handling

1. Implement robust error handling for all operations.
2. Handle edge cases like empty lists, full structures, and invalid inputs.
3. Provide clear error messages to users.

## Memory Management

1. Properly deallocate memory in destructors to prevent memory leaks.
2. Implement deep copy constructors and assignment operators where needed.
3. Use smart pointers if available in your environment.

## Testing Strategy

1. Test each module independently before integration.
2. Test edge cases for each data structure.
3. Test data flow between modules.
4. Perform system testing with real-world scenarios.