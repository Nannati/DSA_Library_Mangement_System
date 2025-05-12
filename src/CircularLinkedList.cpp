#include "../include/CircularLinkedList.hpp"
#include <iostream>
#include <iomanip>
#include <unordered_set>

CircularBookNode::CircularBookNode(const Book& book) : data(book), next(nullptr) {}

CircularBookNode::~CircularBookNode() {}

CircularLinkedList::CircularLinkedList() : head(nullptr), size(0) {}

CircularLinkedList::~CircularLinkedList() {
    if (head == nullptr) {
        return;
    }
    
    CircularBookNode* current = head;
    CircularBookNode* next = nullptr;
    
    do {
        next = current->next;
        delete current;
        current = next;
    } while (current != head && current != nullptr);
    
    head = nullptr;
    size = 0;
}

void CircularLinkedList::addBook(const Book& book) {
    CircularBookNode* newNode = new CircularBookNode(book);
    
    if (head == nullptr) {
        head = newNode;
        head->next = head; // Point to itself to form a circle
    } else {
        CircularBookNode* current = head;
        
        // Find the last node
        while (current->next != head) {
            current = current->next;
        }
        
        // Insert at the end
        current->next = newNode;
        newNode->next = head;
    }
    
    size++;
}

void CircularLinkedList::transferFromStack(Stack& stack) {
    if (stack.isEmpty() && stack.getReturnedBooks().empty()) {
        std::cout << "Stack is empty and no returned books found. Nothing to transfer.\n";
        return;
    }
    
    int transferCount = 0;
    
    // Transfer all books from stack to circular list
    while (!stack.isEmpty()) {
        Book book = stack.pop();
        addBook(book);
        transferCount++;
    }
    
    // Also transfer returned books
    for (const auto& book : stack.getReturnedBooks()) {
        addBook(book);
        transferCount++;
    }
    
    std::cout << transferCount << " books transferred from stack to circular list.\n";
}

void CircularLinkedList::generateBorrowedBooksReport(Stack& stack) {
    // Automatically transfer data from stack if our list is empty
    if (isEmpty()) {
        std::cout << "Automatically transferring data from Stack to generate report...\n";
        transferFromStack(stack);
    }
    
    if (isEmpty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    std::cout << "\n--- Borrowed Books Report ---\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+--------------------+\n";
    std::cout << "| ID    | Title                | Author               | Type           | Language       | Borrower          | Borrowed Date      |\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+--------------------+\n";
    
    CircularBookNode* current = head;
    bool foundBorrowed = false;
    std::unordered_set<int> displayedBooks;
    
    do {
        if (!current->data.getIsAvailable() && displayedBooks.find(current->data.getId()) == displayedBooks.end()) {
            std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                      << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                      << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                      << std::setw(14) << current->data.getPublisherTypeText() << " | "
                      << std::setw(14) << current->data.getLanguageText() << " | "
                      << std::setw(17) << current->data.getBorrowerId() << " | "
                      << std::setw(18) << current->data.getFormattedBorrowDate() << " |\n";
            foundBorrowed = true;
            displayedBooks.insert(current->data.getId());
        }
        current = current->next;
    } while (current != head);
    
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+--------------------+\n";
    
    if (!foundBorrowed) {
        std::cout << "No books are currently borrowed.\n";
    }
}

void CircularLinkedList::generateReturnedBooksReport(Stack& stack) {
    // Automatically transfer data from stack if our list is empty
    if (isEmpty()) {
        std::cout << "Automatically transferring data from Stack to generate report...\n";
        transferFromStack(stack);
    }
    
    std::cout << "\n--- Returned Books Report ---\n";
    std::cout << "+-------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    std::cout << "| ID    | Title                | Type           | Borrower          | Borrowed Date      | Returned Date      |\n";
    std::cout << "+-------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    
    bool foundReturned = false;
    std::unordered_set<int> displayedBooks;
    
    // First check our circular list
    if (!isEmpty()) {
        CircularBookNode* current = head;
        
        do {
            if (current->data.getIsAvailable() && current->data.getBorrowDate() != 0 && 
                displayedBooks.find(current->data.getId()) == displayedBooks.end()) {
                
                std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                          << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                          << std::setw(14) << current->data.getPublisherTypeText() << " | "
                          << std::setw(17) << current->data.getBorrowerId() << " | "
                          << std::setw(18) << current->data.getFormattedBorrowDate() << " | "
                          << std::setw(18) << current->data.getFormattedReturnDate() << " |\n";
                foundReturned = true;
                displayedBooks.insert(current->data.getId());
            }
            current = current->next;
        } while (current != head);
    }
    
    // Also check the stack's returned books vector directly
    for (const auto& book : stack.getReturnedBooks()) {
        if (displayedBooks.find(book.getId()) == displayedBooks.end()) {
            std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                      << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                      << std::setw(14) << book.getPublisherTypeText() << " | "
                      << std::setw(17) << book.getBorrowerId() << " | "
                      << std::setw(18) << book.getFormattedBorrowDate() << " | "
                      << std::setw(18) << book.getFormattedReturnDate() << " |\n";
            foundReturned = true;
            displayedBooks.insert(book.getId());
        }
    }
    
    std::cout << "+-------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    
    if (!foundReturned) {
        std::cout << "No books have been returned yet.\n";
    }
}

void CircularLinkedList::listAvailableBooks(Stack& stack) {
    // Automatically transfer data from stack if our list is empty
    if (isEmpty()) {
        std::cout << "Automatically transferring data from Stack to generate report...\n";
        transferFromStack(stack);
    }
    
    // Also check the global book list for available books
    extern SinglyLinkedList bookList;
    
    std::cout << "\n--- Available Books ---\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+----------------+-------------+\n";
    std::cout << "| ID    | Title                | Author               | Pages  | Pub Date       | Type           | Language    |\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+----------------+-------------+\n";
    
    bool foundAvailable = false;
    std::unordered_set<int> displayedBooks;
    
    // Check our circular list first
    if (!isEmpty()) {
        CircularBookNode* current = head;
        
        do {
            if (current->data.getIsAvailable() && displayedBooks.find(current->data.getId()) == displayedBooks.end()) {
                std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                          << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                          << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                          << std::setw(6) << current->data.getPageCount() << " | "
                          << std::setw(14) << current->data.getPublicationDate() << " | "
                          << std::setw(14) << current->data.getPublisherTypeText() << " | "
                          << std::setw(11) << current->data.getLanguageText() << " |\n";
                foundAvailable = true;
                displayedBooks.insert(current->data.getId());
            }
            current = current->next;
        } while (current != head);
    }
    
    // Also check the global book list for available books
    BookNode* bookCurrent = bookList.getHead();
    while (bookCurrent != nullptr) {
        if (bookCurrent->data.getIsAvailable() && displayedBooks.find(bookCurrent->data.getId()) == displayedBooks.end()) {
            std::cout << "| " << std::left << std::setw(5) << bookCurrent->data.getId() << " | "
                      << std::setw(20) << (bookCurrent->data.getTitle().length() > 18 ? bookCurrent->data.getTitle().substr(0, 17) + "..." : bookCurrent->data.getTitle()) << " | "
                      << std::setw(20) << (bookCurrent->data.getAuthor().length() > 18 ? bookCurrent->data.getAuthor().substr(0, 17) + "..." : bookCurrent->data.getAuthor()) << " | "
                      << std::setw(6) << bookCurrent->data.getPageCount() << " | "
                      << std::setw(14) << bookCurrent->data.getPublicationDate() << " | "
                      << std::setw(14) << bookCurrent->data.getPublisherTypeText() << " | "
                      << std::setw(11) << bookCurrent->data.getLanguageText() << " |\n";
            foundAvailable = true;
            displayedBooks.insert(bookCurrent->data.getId());
        }
        bookCurrent = bookCurrent->next;
    }
    
    std::cout << "+-------+----------------------+----------------------+--------+----------------+----------------+-------------+\n";
    
    if (!foundAvailable) {
        std::cout << "No books are currently available.\n";
    }
}

bool CircularLinkedList::isEmpty() const {
    return head == nullptr;
}

int CircularLinkedList::getSize() const {
    return size;
}
