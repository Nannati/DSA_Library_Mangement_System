#include "../include/Menu.hpp"
#include <iostream>
#include <limits>
#include <iomanip>

// Function declaration for the helper function in DoublyLinkedList.cpp
void displayBookInfo(const Book& book);

// Global declaration of bookList to make it accessible to the Stack class
SinglyLinkedList bookList; 

Menu::Menu() {}

Menu::~Menu() {}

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
                
                std::cout << "Enter publisher type (1: Domestic, 2: Foreign): ";
                if (!(std::cin >> publisherType) || publisherType < 1 || publisherType > 2) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid publisher type. Using default (1: Domestic).\n";
                    publisherType = 1;
                }
                // Convert to 0-based index (1 -> 0, 2 -> 1)
                publisherType--;
                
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
                
                std::cout << "Enter new publisher type (1: Domestic, 2: Foreign): ";
                if (!(std::cin >> newPublisherType) || newPublisherType < 1 || newPublisherType > 2) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid publisher type. Using default (1: Domestic).\n";
                    newPublisherType = 1;
                }
                // Convert to 0-based index (1 -> 0, 2 -> 1)
                newPublisherType--;
                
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
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Reports (Circular LL)              |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Transfer from Stack             |\n";
        std::cout << "| 2. Generate Borrowed Books Report  |\n";
        std::cout << "| 3. Generate Returned Books Report  |\n";
        std::cout << "| 4. List Available Books            |\n";
        std::cout << "| 5. Return to Staff Menu            |\n";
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
                reportList.transferFromStack(borrowStack);
                break;
            case 2:
                reportList.generateBorrowedBooksReport();
                break;
            case 3:
                reportList.generateReturnedBooksReport();
                break;
            case 4:
                reportList.listAvailableBooks();
                break;
            case 5:
                std::cout << "Returning to staff menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 5);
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
        
        int requestId;
        
        switch (choice) {
            case 1:
                requestQueue.displayAllRequests();
                break;
            case 2:
                std::cout << "Enter request ID: ";
                std::cin >> requestId;
                requestQueue.fulfillBookRequest(requestId);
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
        std::cout << "\n+------------------------------------+\n";
        std::cout << "| Analytics (Tree)                   |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "| 1. Report on Borrow Duration       |\n";
        std::cout << "| 2. Report by Publication Year      |\n";
        std::cout << "| 3. Report on Old Books with Long   |\n";
        std::cout << "|    Borrow Duration                 |\n";
        std::cout << "| 4. Return to Staff Menu            |\n";
        std::cout << "+------------------------------------+\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        
        int threshold, year, days;
        
        switch (choice) {
            case 1:
                std::cout << "Enter threshold for days (default 30): ";
                std::cin >> threshold;
                bookTree.reportBorrowDuration(threshold);
                break;
            case 2:
                std::cout << "Enter publication year threshold (default 1950): ";
                std::cin >> year;
                bookTree.reportByPublicationYear(year);
                break;
            case 3:
                std::cout << "Enter publication year threshold (default 1950): ";
                std::cin >> year;
                std::cout << "Enter borrow duration threshold in days (default 30): ";
                std::cin >> days;
                bookTree.reportOldBooksLongBorrowDuration(year, days);
                break;
            case 4:
                std::cout << "Returning to staff menu...\n";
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
        
        int publisherChoice, threshold;
        std::string language;
        
        switch (choice) {
            case 1:
                std::cout << "Filter by: 1. Local Publishers, 2. Foreign Publishers: ";
                std::cin >> publisherChoice;
                bookTree.filterByPublisher(publisherChoice == 1);
                break;
            case 2:
                std::cin.ignore();
                std::cout << "Enter language (e.g., Turkish, English): ";
                std::getline(std::cin, language);
                bookTree.filterByLanguage(language);
                break;
            case 3:
                std::cout << "Enter page count threshold (default 1000): ";
                std::cin >> threshold;
                bookTree.filterByPageCount(threshold);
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
        std::cout << "| 1. Rate a Book                     |\n";
        std::cout << "| 2. List Book Ratings               |\n";
        std::cout << "| 3. Get Book Recommendations        |\n";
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
        
        int bookId, rating;
        
        switch (choice) {
            case 1:
                std::cout << "Enter book ID: ";
                std::cin >> bookId;
                std::cout << "Enter rating (1-5): ";
                std::cin >> rating;
                ratingTable.addBookRating(bookId, rating);
                break;
            case 2:
                ratingTable.listBookRatings();
                break;
            case 3:
                std::cout << "Enter book ID for recommendations: ";
                std::cin >> bookId;
                ratingTable.recommendSimilarBooks(bookId);
                break;
            case 4:
                std::cout << "Returning to user menu...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 4);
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
