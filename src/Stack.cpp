#include "../include/Stack.hpp"
#include <iostream>
#include <algorithm>
#include <iomanip>

// Forward declaration of the displayBookInfo function
void displayBookInfo(const Book& book);

BookStackNode::BookStackNode(const Book& book) : data(book), next(nullptr) {}

BookStackNode::~BookStackNode() {}

Stack::Stack() : top(nullptr), size(0) {}

Stack::~Stack() {
    while (!isEmpty()) {
        pop();
    }
}

void Stack::push(const Book& book) {
    BookStackNode* newNode = new BookStackNode(book);
    newNode->next = top;
    top = newNode;
    size++;
}

Book Stack::pop() {
    if (isEmpty()) {
        std::cout << "Stack is empty. Cannot pop.\n";
        return Book();
    }
    
    BookStackNode* temp = top;
    Book poppedBook = temp->data;
    top = top->next;
    delete temp;
    size--;
    
    return poppedBook;
}

Book Stack::peek() const {
    if (isEmpty()) {
        std::cout << "Stack is empty. Cannot peek.\n";
        return Book();
    }
    
    return top->data;
}

bool Stack::isEmpty() const {
    return top == nullptr;
}

int Stack::getSize() const {
    return size;
}

void Stack::borrowBook(int bookId, const std::string& userId) {
    // First get the full book details from the bookList in Menu
    extern SinglyLinkedList bookList; // Declare external reference to bookList
    
    Book* bookToBorrow = bookList.searchBookById(bookId);
    if (!bookToBorrow) {
        std::cout << "Book with ID " << bookId << " does not exist in the library.\n";
        return;
    }
    
    // Check if the book has already been borrowed
    BookStackNode* current = top;
    while (current != nullptr) {
        if (current->data.getId() == bookId) {
            std::cout << "This book is already borrowed.\n";
            return;
        }
        current = current->next;
    }
    
    // Check if the book has been returned but is being borrowed again
    for (auto& book : returnedBooks) {
        if (book.getId() == bookId) {
            // Create a copy of the book from the library
            Book borrowedBook = *bookToBorrow;
            borrowedBook.borrow(userId);
            
            // Remove from returned books
            auto it = std::find_if(returnedBooks.begin(), returnedBooks.end(),
                [bookId](const Book& b) { return b.getId() == bookId; });
            if (it != returnedBooks.end()) {
                returnedBooks.erase(it);
            }
            
            // Add to borrowed books stack
            push(borrowedBook);
            std::cout << "Book borrowed successfully!\n";
            return;
        }
    }
    
    // If the book is not in the returned list or currently borrowed,
    // borrow directly from the library
    Book newBook = *bookToBorrow;
    newBook.borrow(userId);
    
    // Set book as unavailable in the library
    bookToBorrow->setIsAvailable(false);
    bookToBorrow->setBorrowerId(userId);
    bookToBorrow->setBorrowDate(time(nullptr));
    
    push(newBook);
    std::cout << "Book borrowed successfully!\n";
}

void Stack::listBorrowedBooks() const {
    if (isEmpty()) {
        std::cout << "No books are currently borrowed.\n";
        return;
    }
    
    std::cout << "\n--- Borrowed Books ---\n";
    std::cout << "+-------+----------------------+----------------------+----------------+-------------------+--------------------+\n";
    std::cout << "| ID    | Title                | Author               | Publisher      | Borrower          | Borrowed Date      |\n";
    std::cout << "+-------+----------------------+----------------------+----------------+-------------------+--------------------+\n";
    
    BookStackNode* current = top;
    while (current != nullptr) {
        std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                  << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                  << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                  << std::setw(14) << (current->data.getPublisher().length() > 12 ? current->data.getPublisher().substr(0, 11) + "..." : current->data.getPublisher()) << " | "
                  << std::setw(17) << current->data.getBorrowerId() << " | "
                  << std::setw(18) << current->data.getFormattedBorrowDate() << " |\n";
        current = current->next;
    }
    
    std::cout << "+-------+----------------------+----------------------+----------------+-------------------+--------------------+\n";
}

void Stack::returnBook(int bookId) {
    extern SinglyLinkedList bookList; // Declare external reference to bookList
    
    // First check if this book exists in the library
    Book* libraryBook = bookList.searchBookById(bookId);
    if (!libraryBook) {
        std::cout << "Book with ID " << bookId << " does not exist in the library.\n";
        return;
    }
    
    // Check if the book is actually borrowed (not available in the library)
    if (libraryBook->getIsAvailable()) {
        std::cout << "This book is not currently borrowed.\n";
        return;
    }
    
    if (isEmpty()) {
        std::cout << "No books are currently borrowed in the system.\n";
        return;
    }
    
    // Look through the stack to find the book
    BookStackNode* current = top;
    BookStackNode* prev = nullptr;
    bool found = false;
    
    // Check if the book is at the top of the stack
    if (current != nullptr && current->data.getId() == bookId) {
        Book returnedBook = pop();
        returnedBook.returnBook();
        returnedBooks.push_back(returnedBook);
        
        // Update the library book status
        libraryBook->setIsAvailable(true);
        libraryBook->setReturnDate(time(nullptr));
        
        std::cout << "Book returned successfully!\n";
        return;
    }
    
    // Check if the book is elsewhere in the stack
    while (current != nullptr) {
        if (current->data.getId() == bookId) {
            found = true;
            break;
        }
        prev = current;
        current = current->next;
    }
    
    if (!found) {
        // The book is not in our borrowed stack but is marked as borrowed in the library
        // Let's fix the inconsistency by returning it
        std::cout << "Book not found in the borrow stack, but marked as borrowed in the library. Fixing...\n";
        
        // Create a return record
        Book returnedBook = *libraryBook;
        returnedBook.returnBook();
        returnedBooks.push_back(returnedBook);
        
        // Update library status
        libraryBook->setIsAvailable(true);
        libraryBook->setReturnDate(time(nullptr));
        
        std::cout << "Book returned successfully!\n";
        return;
    }
    
    // Remove the book from the stack
    prev->next = current->next;
    Book returnedBook = current->data;
    delete current;
    size--;
    
    // Mark as returned and add to returned books list
    returnedBook.returnBook();
    returnedBooks.push_back(returnedBook);
    
    // Update the library book status
    libraryBook->setIsAvailable(true);
    libraryBook->setReturnDate(time(nullptr));
    
    std::cout << "Book returned successfully!\n";
}

void Stack::listReturnedBooks() const {
    if (returnedBooks.empty()) {
        std::cout << "No books have been returned yet.\n";
        return;
    }
    
    std::cout << "\n--- Returned Books ---\n";
    std::cout << "+-------+----------------------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    std::cout << "| ID    | Title                | Author               | Publisher      | Borrower          | Borrowed Date      | Returned Date      |\n";
    std::cout << "+-------+----------------------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    
    for (const auto& book : returnedBooks) {
        std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                  << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                  << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                  << std::setw(14) << (book.getPublisher().length() > 12 ? book.getPublisher().substr(0, 11) + "..." : book.getPublisher()) << " | "
                  << std::setw(17) << book.getBorrowerId() << " | "
                  << std::setw(18) << book.getFormattedBorrowDate() << " | "
                  << std::setw(18) << book.getFormattedReturnDate() << " |\n";
    }
    
    std::cout << "+-------+----------------------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
}

const std::vector<Book>& Stack::getReturnedBooks() const {
    return returnedBooks;
}

bool Stack::hasBookBeenReturned(int bookId) const {
    for (const auto& book : returnedBooks) {
        if (book.getId() == bookId) {
            return true;
        }
    }
    return false;
}
