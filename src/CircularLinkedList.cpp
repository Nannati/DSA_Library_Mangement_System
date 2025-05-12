#include "../include/CircularLinkedList.hpp"
#include <iostream>
#include <iomanip>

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
    if (stack.isEmpty()) {
        std::cout << "Stack is empty. Nothing to transfer.\n";
        return;
    }
    
    int transferCount = 0;
    
    // Transfer all books from stack to circular list
    while (!stack.isEmpty()) {
        Book book = stack.pop();
        addBook(book);
        transferCount++;
    }
    
    std::cout << transferCount << " books transferred from stack to circular list.\n";
}

void CircularLinkedList::generateBorrowedBooksReport() const {
    if (isEmpty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    std::cout << "\n--- Borrowed Books Report ---\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+--------------------+\n";
    std::cout << "| ID    | Title                | Author               | Publisher      | Type           | Borrower          | Borrowed Date      |\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+--------------------+\n";
    
    CircularBookNode* current = head;
    bool foundBorrowed = false;
    
    do {
        if (!current->data.getIsAvailable()) {
            std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                      << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                      << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                      << std::setw(14) << (current->data.getPublisher().length() > 12 ? current->data.getPublisher().substr(0, 11) + "..." : current->data.getPublisher()) << " | "
                      << std::setw(14) << current->data.getPublisherTypeText() << " | "
                      << std::setw(17) << current->data.getBorrowerId() << " | "
                      << std::setw(18) << current->data.getFormattedBorrowDate() << " |\n";
            foundBorrowed = true;
        }
        current = current->next;
    } while (current != head);
    
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+--------------------+\n";
    
    if (!foundBorrowed) {
        std::cout << "No books are currently borrowed.\n";
    }
}

void CircularLinkedList::generateReturnedBooksReport() const {
    if (isEmpty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    std::cout << "\n--- Returned Books Report ---\n";
    std::cout << "+-------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    std::cout << "| ID    | Title                | Type           | Borrower          | Borrowed Date      | Returned Date      |\n";
    std::cout << "+-------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    
    CircularBookNode* current = head;
    bool foundReturned = false;
    
    do {
        if (current->data.getIsAvailable() && current->data.getBorrowDate() != 0) {
            std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                      << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                      << std::setw(14) << current->data.getPublisherTypeText() << " | "
                      << std::setw(17) << current->data.getBorrowerId() << " | "
                      << std::setw(18) << current->data.getFormattedBorrowDate() << " | "
                      << std::setw(18) << current->data.getFormattedReturnDate() << " |\n";
            foundReturned = true;
        }
        current = current->next;
    } while (current != head);
    
    std::cout << "+-------+----------------------+----------------+-------------------+--------------------+--------------------+\n";
    
    if (!foundReturned) {
        std::cout << "No books have been returned yet.\n";
    }
}

void CircularLinkedList::listAvailableBooks() const {
    if (isEmpty()) {
        std::cout << "No books available.\n";
        return;
    }
    
    std::cout << "\n--- Available Books ---\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+----------------+------------+-------------+\n";
    std::cout << "| ID    | Title                | Author               | Pages  | Pub Date       | Publisher      | Type       | Language    |\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+----------------+------------+-------------+\n";
    
    CircularBookNode* current = head;
    bool foundAvailable = false;
    
    do {
        if (current->data.getIsAvailable()) {
            std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                      << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                      << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                      << std::setw(6) << current->data.getPageCount() << " | "
                      << std::setw(14) << current->data.getPublicationDate() << " | "
                      << std::setw(14) << (current->data.getPublisher().length() > 12 ? current->data.getPublisher().substr(0, 11) + "..." : current->data.getPublisher()) << " | "
                      << std::setw(10) << current->data.getPublisherTypeText() << " | "
                      << std::setw(11) << current->data.getLanguageText() << " |\n";
            foundAvailable = true;
        }
        current = current->next;
    } while (current != head);
    
    std::cout << "+-------+----------------------+----------------------+--------+----------------+----------------+------------+-------------+\n";
    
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
