#include "../include/Menu.hpp"
#include <iostream>
#include <limits>
#include <iomanip>

// Function declaration for the helper function in DoublyLinkedList.cpp
void displayBookInfo(const Book& book);

// Global declaration of bookList to make it accessible to the Stack class
SinglyLinkedList bookList; 

Menu::Menu() {
    // Initialize mock data
    initializeMockData();
}

Menu::~Menu() {}

void Menu::initializeMockData() {
    // Add mock users - staff and regular user
    User staffUser("S001", "mahi", "mahi", "Staff");
    User regularUser("U001", "mahi", "mahi", "User");
    
    users.push_back(staffUser);
    users.push_back(regularUser);
    
    //std::cout << "Mock users created:\n";
    //std::cout << "1. Staff User - ID: S001, Username: mahi, Password: mahi\n";
    //std::cout << "2. Regular User - ID: U001, Username: mahi, Password: mahi\n\n";
    
    // Add 5 mock books
    Book book1(1, "The Great Gatsby", "F. Scott Fitzgerald", 180, "10-04-1925", 1, 1, "Classic"); // Foreign publisher (1)
    Book book2(2, "To Kill a Mockingbird", "Harper Lee", 281, "11-07-1960", 0, 1, "Fiction");   // Local publisher (0)
    Book book3(3, "Küçük Prens", "Antoine de Saint-Exupéry", 96, "06-04-1943", 0, 0, "Fantasy"); // Local publisher (0)
    Book book4(4, "Sefiller", "Victor Hugo", 1463, "22-11-1862", 0, 0, "Historical Fiction");   // Local publisher (0)
    Book book5(5, "1984", "George Orwell", 328, "08-06-1949", 1, 1, "Dystopian"); // Foreign publisher (1)
    Book book6(6, "Gatsby", "F. Scott Fitzgerald", 180, "10-04-1925", 1, 1, "Classic"); // Foreign publisher (1)
    Book book7(7, "Mockingbird", "Harper Lee", 281, "11-07-1960", 0, 1, "Fiction");   // Local publisher (0)
    Book book8(8, "Küçük", "Antoine de Saint-Exupéry", 96, "06-04-1943", 0, 0, "Fantasy"); // Local publisher (0)
    Book book9(9, "Les Misérables", "Victor Hugo", 1463, "22-11-1862", 1, 1, "Historical Fiction");   // Foreign publisher (1)
    Book book10(10, "Animal Farm", "George Orwell", 112, "08-06-1945", 1, 1, "Dystopian"); // Foreign publisher (1)
    
    // Add books to the list
    bookList.addBook(book1);
    bookList.addBook(book2);
    bookList.addBook(book3);
    bookList.addBook(book4);
    bookList.addBook(book5);
    bookList.addBook(book6);
    bookList.addBook(book7);
    bookList.addBook(book8);
    bookList.addBook(book9);
    bookList.addBook(book10);
    
    // Also add books to the Tree for filtering operations
    bookTree.insert(book1);
    bookTree.insert(book2);
    bookTree.insert(book3);
    bookTree.insert(book4);
    bookTree.insert(book5);
    bookTree.insert(book6);
    bookTree.insert(book7);
    bookTree.insert(book8);
    bookTree.insert(book9);
    bookTree.insert(book10);
    
    std::cout << "10 mock books added to the library.\n";
}

void Menu::showMainMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+----------------------+\n";
        std::cout << "|      Main Menu       |\n";
        std::cout << "+----------------------+\n";
        std::cout << "| 1. Staff Login       |\n";
        std::cout << "| 2. User Login        |\n";
        std::cout << "| 3. Sign Up           |\n";
        std::cout << "| 4. Exit              |\n";
        std::cout << "+----------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                if (login("Staff")) {
                    showStaffMenu();
                } else {
                    std::cout << "Login failed. Please try again.\n";
                }
                break;
            case 2:
                if (login("User")) {
                    showUserMenu();
                } else {
                    std::cout << "Login failed. Please try again.\n";
                }
                break;
            case 3:
                signUp();
                break;
            case 4:
                std::cout << "Exiting program...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
}

void Menu::showStaffMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "|           Staff Menu               |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Book Management (Singly LL)     |\n";
        std::cout << "| 2. Reports (Circular LL)           |\n";
        std::cout << "| 3. Request Management (Queue)      |\n";
        std::cout << "| 4. Analytics (Tree)                |\n";
        std::cout << "| 5. Ratings (Hash)                  |\n";
        std::cout << "| 6. Return to Main Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                bookManagementMenu();
                break;
            case 2:
                reportsMenu();
                break;
            case 3:
                requestManagementMenu();
                break;
            case 4:
                analyticsMenu();
                break;
            case 5:
                ratingsMenu();
                break;
            case 6:
                std::cout << "Returning to main menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);
}

void Menu::showUserMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "|           User Menu                |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Book Comments & Collection      |\n";
        std::cout << "| 2. Borrow & Return                 |\n";
        std::cout << "| 3. Book Requests                   |\n";
        std::cout << "| 4. Book Filters                    |\n";
        std::cout << "| 5. Ratings & Recommendations       |\n";
        std::cout << "| 6. Return to Main Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                commentsAndCollectionMenu();
                break;
            case 2:
                borrowAndReturnMenu();
                break;
            case 3:
                requestsMenu();
                break;
            case 4:
                filtersMenu();
                break;
            case 5:
                ratingsAndRecommendationsMenu();
                break;
            case 6:
                std::cout << "Returning to main menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);
}

void Menu::bookManagementMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Book Management (Singly LL)        |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Add Book                        |\n";
        std::cout << "| 2. Edit Book by Title              |\n";
        std::cout << "| 3. Delete Book by ID               |\n";
        std::cout << "| 4. List All Books with Timestamps  |\n";
        std::cout << "| 5. Search Book by ID               |\n";
        std::cout << "| 6. Get Total Book Count            |\n";
        std::cout << "| 7. Sort Books by Page Count        |\n";
        std::cout << "| 8. List 5 Oldest Books             |\n";
        std::cout << "| 9. Add Damage Note to a Book       |\n";
        std::cout << "| 10. List Damaged Books             |\n";
        std::cout << "| 11. Return to Staff Menu           |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        // Declare all variables at the beginning before the switch statement
        int bookId = 0;
        std::string title, author, damageNote;
        std::string newTitle, newAuthor;
        int pageCount = 0, publicationYear = 0;
        int publisherType = 0, language = 0;
        std::string publicationDate, publisher, category;
        int newPageCount = 0, newPublicationYear = 0, newLanguage = 0, newPublisherType = 0;
        std::string newPublicationDate, newPublisher, newCategory;
        Book newBook, updatedBook;
        
        switch (choice) {
            case 1:
                std::cin.ignore();
                std::cout << "Enter book ID: ";
                if (!(std::cin >> bookId)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid book ID. Please enter a number.\n";
                    break;
                }
                
                // Check if book ID already exists
                if (bookList.bookIdExists(bookId)) {
                    std::cout << "Error: A book with ID " << bookId << " already exists.\n";
                    break;
                }
                
                std::cin.ignore();
                std::cout << "Enter book title: ";
                std::getline(std::cin, title);
                std::cout << "Enter author: ";
                std::getline(std::cin, author);
                std::cout << "Enter page count: ";
                if (!(std::cin >> pageCount)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid page count. Please enter a number.\n";
                    break;
                }
                
                std::cin.ignore();
                std::cout << "Enter publication date (DD-MM-YYYY): ";
                std::getline(std::cin, publicationDate);
                
                std::cout << "Enter publisher type (0: Local, 1: Foreign): ";
                if (!(std::cin >> publisherType) || (publisherType != 0 && publisherType != 1)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid publisher type. Using default (0: Local).\n";
                    publisherType = 0;
                }
                
                std::cout << "Enter language (0: Turkish, 1: English): ";
                if (!(std::cin >> language) || language < 0 || language > 1) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid language. Using default (0: Turkish).\n";
                    language = 0;
                }
                
                std::cin.ignore();
                std::cout << "Enter category/genre: ";
                std::getline(std::cin, category);
                
                newBook.setId(bookId);
                newBook.setTitle(title);
                newBook.setAuthor(author);
                newBook.setPageCount(pageCount);
                newBook.setPublicationDate(publicationDate);
                newBook.setPublisherType(publisherType);
                newBook.setLanguage(language);
                newBook.setCategory(category);
                newBook.setAddedDate(time(nullptr));
                
                bookList.addBook(newBook);
                break;
            case 2:
                std::cin.ignore();
                std::cout << "Enter book title to edit: ";
                std::getline(std::cin, title);
                std::cout << "Enter new title: ";
                std::getline(std::cin, newTitle);
                std::cout << "Enter new author: ";
                std::getline(std::cin, newAuthor);
                
                std::cout << "Enter new page count: ";
                if (!(std::cin >> newPageCount)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid page count. Using original value.\n";
                    break;
                }
                
                std::cin.ignore();
                std::cout << "Enter new publication date (DD-MM-YYYY): ";
                std::getline(std::cin, newPublicationDate);
                
                std::cout << "Enter new publisher type (0: Local, 1: Foreign): ";
                if (!(std::cin >> newPublisherType) || (newPublisherType != 0 && newPublisherType != 1)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid publisher type. Using default (0: Local).\n";
                    newPublisherType = 0;
                }
                
                std::cout << "Enter new language (0: Turkish, 1: English): ";
                if (!(std::cin >> newLanguage) || newLanguage < 0 || newLanguage > 1) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid language. Using default (0: Turkish).\n";
                    newLanguage = 0;
                }
                
                std::cin.ignore();
                std::cout << "Enter new category/genre: ";
                std::getline(std::cin, newCategory);
                
                updatedBook.setTitle(newTitle);
                updatedBook.setAuthor(newAuthor);
                updatedBook.setPageCount(newPageCount);
                updatedBook.setPublicationDate(newPublicationDate);
                updatedBook.setPublisherType(newPublisherType);
                updatedBook.setLanguage(newLanguage);
                updatedBook.setCategory(newCategory);
                
                bookList.editBookByTitle(title, updatedBook);
                break;
            case 3:
                std::cout << "Enter book ID to delete: ";
                std::cin >> bookId;
                bookList.removeBookById(bookId);
                break;
            case 4:
                bookList.displayAllBooksWithTimestamps();
                break;
            case 5:
                std::cout << "Enter book ID to search: ";
                std::cin >> bookId;
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                } else {
                    std::cout << "Book not found.\n";
                }
                break;
            case 6:
                std::cout << "Total number of books: " << bookList.getTotalBookCount() << "\n";
                break;
            case 7:
                bookList.sortBooksByPageCount();
                break;
            case 8:
                bookList.listOldestFiveBooks();
                break;
            case 9:
                std::cout << "Enter book ID to add damage note: ";
                std::cin >> bookId;
                std::cin.ignore();
                std::cout << "Enter damage note: ";
                std::getline(std::cin, damageNote);
                bookList.addDamageNoteToBook(bookId, damageNote);
                break;
            case 10:
                bookList.listDamagedBooks();
                break;
            case 11:
                std::cout << "Returning to staff menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 11);
}

void Menu::commentsAndCollectionMenu() {
    int choice = 0;
    std::string currentUserId = "U001"; // Set a default user ID
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Comments & Collection (Doubly CLL) |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Add Comment to Book             |\n";
        std::cout << "| 2. View Comments for Book          |\n";
        std::cout << "| 3. Create Collection               |\n";
        std::cout << "| 4. Add Book to Collection          |\n";
        std::cout << "| 5. Update Read Status              |\n";
        std::cout << "| 6. Remove Book from Collection     |\n";
        std::cout << "| 7. View Collection                 |\n";
        std::cout << "| 8. Return to User Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        int bookId;
        std::string comment;
        Book book;
        bool readStatus;
        
        switch (choice) {
            case 1:
                std::cout << "Enter book ID: ";
                std::cin >> bookId;
                
                // Check if the book exists and display it
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    
                    std::cin.ignore();
                    std::cout << "Enter your comment: ";
                    std::getline(std::cin, comment);
                    userList.addCommentToBook(bookId, comment);
                } else {
                    std::cout << "Book not found. Cannot add comment to non-existent book.\n";
                }
                break;
            case 2:
                std::cout << "Enter book ID: ";
                std::cin >> bookId;
                
                // Check if the book exists and display it
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    userList.displayCommentsForBook(bookId);
                } else {
                    std::cout << "Book not found. No comments to display.\n";
                }
                break;
            case 3:
                userList.createUserCollection();
                break;
            case 4:
                if (!userList.hasCollectionBeenCreated()) {
                    std::cout << "Please create a collection first.\n";
                    break;
                }
                std::cout << "Enter book ID: ";
                std::cin >> bookId;
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    userList.addBookToCollection(*foundBook);
                } else {
                    std::cout << "Book not found in the library.\n";
                }
                break;
            case 5:
                std::cout << "Enter book ID: ";
                std::cin >> bookId;
                
                // Check if book exists in collection
                if (!userList.hasCollectionBeenCreated()) {
                    std::cout << "Please create a collection first.\n";
                    break;
                }
                
                // Display the book if it exists in the library
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    
                    std::cout << "Has the book been read? (1 for Yes, 0 for No): ";
                    std::cin >> readStatus;
                    userList.updateReadStatus(bookId, readStatus);
                } else {
                    std::cout << "Book not found in the library.\n";
                }
                break;
            case 6:
                std::cout << "Enter book ID to remove: ";
                std::cin >> bookId;
                
                // Check if book exists in collection
                if (!userList.hasCollectionBeenCreated()) {
                    std::cout << "Please create a collection first.\n";
                    break;
                }
                
                // Display the book if it exists in the library
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    userList.removeBookFromCollection(bookId);
                } else {
                    std::cout << "Book not found in the library.\n";
                }
                break;
            case 7:
                userList.displayUserCollection();
                break;
            case 8:
                std::cout << "Returning to user menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8);
}

void Menu::reportsMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+-----------------------------------------------------------------------------------+\n";
        std::cout << "| Reports (Circular LL)                                                            |\n";
        std::cout << "+-----------------------------------------------------------------------------------+\n";
        std::cout << "| 1. Generate report of borrowed books                                             |\n";
        std::cout << "| 2. Generate report of returned books                                             |\n";
        std::cout << "| 3. List accessible (not borrowed) books in library                               |\n";
        std::cout << "| 4. Return to Staff Menu                                                          |\n";
        std::cout << "+-----------------------------------------------------------------------------------+\n";
        std::cout << "Enter your choice (1-4): ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                reportList.generateBorrowedBooksReport(borrowStack);
                break;
            case 2:
                reportList.generateReturnedBooksReport(borrowStack);
                break;
            case 3:
                reportList.listAvailableBooks(borrowStack);
                break;
            case 4:
                std::cout << "Returning to staff menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
}

void Menu::borrowAndReturnMenu() {
    int choice = 0;
    std::string currentUserId = "U001"; // Set a default user ID
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Borrow & Return (Stack)            |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Borrow Book                     |\n";
        std::cout << "| 2. List Borrowed Books             |\n";
        std::cout << "| 3. Return Book                     |\n";
        std::cout << "| 4. List Returned Books             |\n";
        std::cout << "| 5. Return to User Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        int bookId;
        
        switch (choice) {
            case 1:
                std::cout << "Enter book ID: ";
                std::cin >> bookId;
                
                // Check if the book exists and display it
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    
                    // Use the current user ID without asking
                    std::cout << "Using current user ID: " << currentUserId << "\n";
                    borrowStack.borrowBook(bookId, currentUserId);
                } else {
                    std::cout << "Book not found. Cannot borrow non-existent book.\n";
                }
                break;
            case 2:
                // List books borrowed by the current user
                std::cout << "Listing books borrowed by user ID: " << currentUserId << "\n";
                borrowStack.listBorrowedBooks();
                break;
            case 3:
                std::cout << "Enter book ID to return: ";
                std::cin >> bookId;
                
                // Check if the book exists and display it
                if (Book* foundBook = bookList.searchBookById(bookId)) {
                    std::cout << "Book found:\n";
                    displayBookInfo(*foundBook);
                    
                    // Check if this book was borrowed by the current user
                    if (foundBook->getBorrowerId() == currentUserId) {
                        borrowStack.returnBook(bookId);
                    } else if (foundBook->getBorrowerId().empty()) {
                        std::cout << "This book is not currently borrowed.\n";
                    } else {
                        std::cout << "This book was borrowed by user " << foundBook->getBorrowerId() 
                                  << ", not by you (" << currentUserId << ").\n";
                    }
                } else {
                    std::cout << "Book not found. Cannot return non-existent book.\n";
                }
                break;
            case 4:
                borrowStack.listReturnedBooks();
                break;
            case 5:
                std::cout << "Returning to user menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);
}

void Menu::requestManagementMenu() {
    int choice = 0;
    int requestId;
    int highestId = 0;
    BookNode* current = nullptr;
    Book* newBook = nullptr;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Request Management (Queue)         |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Display All Requests            |\n";
        std::cout << "| 2. Fulfill Book Request            |\n";
        std::cout << "| 3. Return to Staff Menu            |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        switch (choice) {
            case 1:
                requestQueue.displayAllRequests();
                break;
            case 2:
                std::cout << "Enter request ID: ";
                std::cin >> requestId;
                requestQueue.fulfillBookRequest(requestId);
                
                // Add the newly created book to the tree
                // Get the highest ID book (the one we just created)
                highestId = 0;
                current = bookList.getHead();
                while (current != nullptr) {
                    if (current->data.getId() > highestId) {
                        highestId = current->data.getId();
                    }
                    current = current->next;
                }
                
                // Find the book with the highest ID and add it to the tree
                newBook = bookList.searchBookById(highestId);
                if (newBook != nullptr) {
                    bookTree.insert(*newBook);
                    std::cout << "Book also added to the tree for filtering operations.\n";
                }
                break;
            case 3:
                std::cout << "Returning to staff menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 3);
}

void Menu::requestsMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Book Requests (Queue)              |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Request Book                    |\n";
        std::cout << "| 2. Request Academic Book           |\n";
        std::cout << "| 3. View All Requests               |\n";
        std::cout << "| 4. Return to User Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        Book bookDetails;
        std::string title, author;
        
        switch (choice) {
            case 1:
                std::cin.ignore();
                std::cout << "Enter book title: ";
                std::getline(std::cin, title);
                std::cout << "Enter author name: ";
                std::getline(std::cin, author);
                
                bookDetails.setTitle(title);
                bookDetails.setAuthor(author);
                
                requestQueue.enqueue(bookDetails, 0);
                break;
            case 2:
                std::cin.ignore();
                std::cout << "Enter academic book title: ";
                std::getline(std::cin, title);
                std::cout << "Enter author name: ";
                std::getline(std::cin, author);
                
                bookDetails.setTitle(title);
                bookDetails.setAuthor(author);
                
                requestQueue.requestAcademicBook(bookDetails);
                break;
            case 3:
                requestQueue.displayAllRequests();
                break;
            case 4:
                std::cout << "Returning to user menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
}

void Menu::analyticsMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------------------------------------------------+\n";
        std::cout << "| Library Analytics Dashboard (Tree)                                           |\n";
        std::cout << "+------------------------------------------------------------------------------+\n";
        std::cout << "| 1. Borrow Duration Analysis - Track books by borrowing period               |\n";
        std::cout << "| 2. Publication Year Analysis - Analyze books by publication date            |\n";
        std::cout << "| 3. Historical Borrowing Analysis - Find old books with long borrow periods  |\n";
        std::cout << "| 4. Return to Staff Menu                                                     |\n";
        std::cout << "+------------------------------------------------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        // Skip processing if user wants to return to menu
        if (choice == 4) {
            std::cout << "Returning to staff menu...\n";
            break;
        }
        
        int threshold, year, days, filterOption;
        
        // First add all borrowed books to the tree structure automatically
        std::cout << "\nAutomatically adding borrowed and returned books to the tree structure...\n";
        int addedCount = 0;
        
        // Add books from the stack to the tree
        if (!borrowStack.isEmpty()) {
            // We need to access the borrowed books in a different way
            // Get all the books from the library that are currently borrowed
            BookNode* current = bookList.getHead();
            while (current != nullptr) {
                if (!current->data.getIsAvailable()) {
                    bookTree.insert(current->data);
                    addedCount++;
                }
                current = current->next;
            }
        }
        
        // Also add returned books to the tree
        for (const auto& book : borrowStack.getReturnedBooks()) {
            bookTree.insert(book);
            addedCount++;
        }
        
        // Check if any books were added to the tree
        if (addedCount == 0) {
            std::cout << "No borrowed or returned books found to add to the tree.\n";
            std::cout << "Returning to analytics menu. Please select another option.\n";
            continue; // Skip the rest of this iteration and go back to menu
        }
        
        std::cout << addedCount << " books added to the tree structure for analysis.\n\n";
        
        switch (choice) {
            case 1:
                std::cout << "Enter threshold for days (default 30): ";
                std::cin >> threshold;
                
                std::cout << "Select filter option:\n";
                std::cout << "0. Show books borrowed for less than " << threshold << " days\n";
                std::cout << "1. Show books borrowed for " << threshold << " days or more\n";
                std::cout << "2. Show both categories\n";
                std::cout << "Enter your choice (0-2): ";
                std::cin >> filterOption;
                
                if (filterOption < 0 || filterOption > 2) {
                    std::cout << "Invalid option. Showing both categories by default.\n";
                    filterOption = 2;
                }
                
                // Call the appropriate report function based on the filter option
                bookTree.reportBorrowDuration(threshold, filterOption);
                break;
                
            case 2:
                std::cout << "Enter publication year threshold (default 1950): ";
                std::cin >> year;
                
                std::cout << "Select filter option:\n";
                std::cout << "0. Show books published before " << year << "\n";
                std::cout << "1. Show books published in or after " << year << "\n";
                std::cout << "2. Show both categories\n";
                std::cout << "Enter your choice (0-2): ";
                std::cin >> filterOption;
                
                if (filterOption < 0 || filterOption > 2) {
                    std::cout << "Invalid option. Showing both categories by default.\n";
                    filterOption = 2;
                }
                
                // Call the appropriate report function based on the filter option
                bookTree.reportByPublicationYear(year, filterOption);
                break;
                
            case 3:
                std::cout << "Enter publication year threshold (default 1950): ";
                std::cin >> year;
                std::cout << "Enter borrow duration threshold in days (default 30): ";
                std::cin >> days;
                bookTree.reportOldBooksLongBorrowDuration(year, days);
                break;
                
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
}

void Menu::filtersMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Book Filters (Tree)                |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Filter by Publisher             |\n";
        std::cout << "| 2. Filter by Language              |\n";
        std::cout << "| 3. Filter by Page Count            |\n";
        std::cout << "| 4. Return to User Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        int publisherChoice, pageRangeChoice;
        std::string language;
        
        switch (choice) {
            case 1:
                std::cout << "Filter by publisher type:\n";
                std::cout << "0. Local Publishers\n";
                std::cout << "1. Foreign Publishers\n";
                std::cout << "Enter your choice (0-1): ";
                std::cin >> publisherChoice;
                if (publisherChoice != 0 && publisherChoice != 1) {
                    std::cout << "Invalid choice. Showing Local Publishers by default.\n";
                    publisherChoice = 0;
                }
                bookTree.filterByPublisher(publisherChoice == 0);
                break;
            case 2:
                std::cin.ignore();
                std::cout << "Enter language (0: Turkish, 1: English): ";
                std::getline(std::cin, language);
                bookTree.filterByLanguage(language);
                break;
            case 3:
                std::cout << "Select page range to filter:\n";
                std::cout << "1. 0-250 pages\n";
                std::cout << "2. 251-500 pages\n";
                std::cout << "3. 501-750 pages\n";
                std::cout << "4. 751-1000 pages\n";
                std::cout << "5. More than 1000 pages\n";
                std::cout << "Enter your choice (1-5): ";
                std::cin >> pageRangeChoice;
                if (pageRangeChoice < 1 || pageRangeChoice > 5) {
                    std::cout << "Invalid choice. Using default range (0-1000 pages).\n";
                    pageRangeChoice = 0;
                }
                bookTree.filterByPageCount(pageRangeChoice);
                break;
            case 4:
                std::cout << "Returning to user menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
}

void Menu::ratingsMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Ratings (Hash)                     |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. List Highly Rated Books         |\n";
        std::cout << "| 2. Return to Staff Menu            |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        float threshold;
        
        switch (choice) {
            case 1:
                std::cout << "Enter rating threshold (default 4.0): ";
                std::cin >> threshold;
                ratingTable.listHighlyRatedBooks(threshold);
                break;
            case 2:
                std::cout << "Returning to staff menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 2);
}

void Menu::ratingsAndRecommendationsMenu() {
    int choice = 0;
    
    do {
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Ratings & Recommendations (Hash)   |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Add & Rate Borrowed Books       |\n";
        std::cout << "| 2. Rate a Book                     |\n";
        std::cout << "| 3. List Book Ratings               |\n";
        std::cout << "| 4. Get Book Recommendations        |\n";
        std::cout << "| 5. Return to User Menu             |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        int bookId, rating;
        Book* book;
        
        switch (choice) {
            case 1:
                // Add borrowed books to hash table and rate them
                if (borrowStack.isEmpty()) {
                    std::cout << "You haven't borrowed any books yet.\n";
                } else {
                    // Get all borrowed books from the stack and add to hash table
                    std::cout << "\nAdding borrowed books to hash table and rating them...\n";
                    
                    // We need to access the books in borrowStack
                    // For this example, we'll use the current user's borrowed books
                    std::string currentUserId = "U001"; // Default user
                    
                    int addedCount = 0;
                    
                    // Note: This is a simplification since we don't have direct access to the borrowed books
                    // In a real implementation, you would iterate through all borrowed books
                    BookNode* current = bookList.getHead();
                    while (current != nullptr) {
                        if (!current->data.getIsAvailable() && 
                            current->data.getBorrowerId() == currentUserId) {
                            // Show the book and ask for rating
                            std::cout << "\nBook: " << current->data.getTitle() 
                                      << " | Category: " << current->data.getCategory()
                                      << " | ID: " << current->data.getId() << "\n";
                            
                            int bookRating = 0;
                            std::cout << "Rate this book (1-5) or 0 to skip: ";
                            if (!(std::cin >> bookRating) || bookRating < 0 || bookRating > 5) {
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                std::cout << "Invalid rating. Skipping this book.\n";
                                continue;
                            }
                            
                            // Add this book to the hash table
                            ratingTable.insert(current->data.getId(), current->data);
                            addedCount++;
                            
                            // Add rating if provided
                            if (bookRating > 0) {
                                ratingTable.addBookRating(current->data.getId(), bookRating);
                            }
                            
                            // Try to suggest similar books immediately
                            std::cout << "\nSuggested books in the same category (" << current->data.getCategory() << "):\n";
                            ratingTable.recommendSimilarBooks(current->data.getId());
                        }
                        current = current->next;
                    }
                    
                    if (addedCount == 0) {
                        std::cout << "No borrowed books found for the current user.\n";
                    } else {
                        std::cout << "\nAdded and rated " << addedCount << " borrowed books.\n";
                    }
                }
                break;
                
            case 2:
                // Rate a book
                std::cout << "Enter book ID to rate: ";
                if (!(std::cin >> bookId)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid ID. Please enter a number.\n";
                    break;
                }
                
                // Verify the book exists in the library
                book = bookList.searchBookById(bookId);
                if (!book) {
                    std::cout << "Error: Book with ID " << bookId << " does not exist in the library.\n";
                    break;
                }
                
                // Show book details before rating
                std::cout << "Book found:\n";
                displayBookInfo(*book);
                
                std::cout << "Enter rating (1-5): ";
                if (!(std::cin >> rating) || rating < 1 || rating > 5) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid rating. Please enter a number between 1 and 5.\n";
                    break;
                }
                
                ratingTable.addBookRating(bookId, rating);
                break;
                
            case 3:
                // List book ratings
                ratingTable.listBookRatings();
                break;
                
            case 4:
                // Get book recommendations
                std::cout << "Enter book ID for recommendations: ";
                if (!(std::cin >> bookId)) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid ID. Please enter a number.\n";
                    break;
                }
                
                // Verify the book exists
                book = bookList.searchBookById(bookId);
                if (!book) {
                    std::cout << "Error: Book with ID " << bookId << " does not exist in the library.\n";
                    break;
                }
                
                // Show book details before providing recommendations
                std::cout << "Finding recommendations for:\n";
                displayBookInfo(*book);
                
                ratingTable.recommendSimilarBooks(bookId);
                break;
                
            case 5:
                std::cout << "Returning to user menu...\n";
                break;
                
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);
}

void Menu::signUp() {
    User newUser;
    std::string username, password, id;
    int roleChoice;
    
    std::cout << "Enter user ID: ";
    std::cin >> id;
    std::cout << "Choose a username: ";
    std::cin >> username;
    std::cout << "Choose a password: ";
    std::cin >> password;
    
    do {
        std::cout << "Select role:\n1. Staff\n2. User\nYour choice: ";
        std::cin >> roleChoice;
        if (roleChoice == 1)
            newUser = User(id, username, password, "Staff");
        else if (roleChoice == 2)
            newUser = User(id, username, password, "User");
        else
            std::cout << "Invalid choice. Please enter 1 or 2.\n";
    } while (roleChoice != 1 && roleChoice != 2);
    
    users.push_back(newUser);
    std::cout << "Sign up successful! You can now log in.\n";
}

bool Menu::login(const std::string& requiredRole) {
    std::string username, password;
    
    std::cout << requiredRole << " Login\n";
    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Password: ";
    std::cin >> password;
    
    for (const User& user : users) {
        if (user.getUsername() == username && user.getPassword() == password && user.getRole() == requiredRole) {
            return true;
        }
    }
    return false;
}
