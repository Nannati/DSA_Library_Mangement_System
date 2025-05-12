#include "../include/Queue.hpp"
#include "../include/SinglyLinkedList.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

// Forward declaration of the global bookList
extern SinglyLinkedList bookList;

RequestQueueNode::RequestQueueNode(int requestId, const Book& requestedBook, int priority)
    : requestId(requestId), requestedBook(requestedBook), priority(priority), next(nullptr) {}

RequestQueueNode::~RequestQueueNode() {}

Queue::Queue() : front(nullptr), rear(nullptr), size(0), nextRequestId(1) {}

Queue::~Queue() {
    while (!isEmpty()) {
        dequeue();
    }
}

void Queue::enqueue(const Book& requestedBook, int priority) {
    RequestQueueNode* newNode = new RequestQueueNode(nextRequestId++, requestedBook, priority);
    
    // If queue is empty
    if (isEmpty()) {
        front = rear = newNode;
    }
    // If new node has higher priority than front
    else if (priority > front->priority) {
        newNode->next = front;
        front = newNode;
    }
    // Find position based on priority
    else {
        RequestQueueNode* current = front;
        
        // Find position to insert based on priority
        while (current->next != nullptr && current->next->priority >= priority) {
            current = current->next;
        }
        
        // Insert after current
        newNode->next = current->next;
        current->next = newNode;
        
        // Update rear if inserting at the end
        if (current == rear) {
            rear = newNode;
        }
    }
    
    size++;
    std::cout << "Book request added to queue with ID: " << (nextRequestId - 1) << "\n";
}

Book Queue::dequeue() {
    if (isEmpty()) {
        std::cout << "Queue is empty. Cannot dequeue.\n";
        return Book();
    }
    
    RequestQueueNode* temp = front;
    Book dequeuedBook = temp->requestedBook;
    
    front = front->next;
    delete temp;
    size--;
    
    // If queue becomes empty after dequeue
    if (front == nullptr) {
        rear = nullptr;
    }
    
    return dequeuedBook;
}

Book Queue::peek() const {
    if (isEmpty()) {
        std::cout << "Queue is empty. Cannot peek.\n";
        return Book();
    }
    
    return front->requestedBook;
}

bool Queue::isEmpty() const {
    return front == nullptr;
}

int Queue::getSize() const {
    return size;
}

void Queue::fulfillBookRequest(int requestId) {
    if (isEmpty()) {
        std::cout << "No book requests in queue.\n";
        return;
    }
    
    // Find the request node to fulfill
    RequestQueueNode* current = front;
    RequestQueueNode* prev = nullptr;
    
    while (current != nullptr && current->requestId != requestId) {
        prev = current;
        current = current->next;
    }
    
    if (current == nullptr) {
        std::cout << "Request with ID " << requestId << " not found.\n";
        return;
    }
    
    // Get the book details from the request
    Book fulfilledBook = current->requestedBook;
    
    // Generate a new book with the requested title and author, but random attributes
    Book newBook;
    
    // Set the highest ID + 1 for the new book
    int highestId = 0;
    BookNode* bookCurrent = bookList.getHead();
    while (bookCurrent != nullptr) {
        if (bookCurrent->data.getId() > highestId) {
            highestId = bookCurrent->data.getId();
        }
        bookCurrent = bookCurrent->next;
    }
    
    // Initialize random seed
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    // Generate random attributes
    int newId = highestId + 1;
    int pageCount = 50 + (std::rand() % 951); // Random page count between 50 and 1000
    
    // Random publication date (DD-MM-YYYY)
    int day = 1 + (std::rand() % 28);
    int month = 1 + (std::rand() % 12);
    int year = 1950 + (std::rand() % 73); // Random year between 1950 and 2023
    std::string publicationDate = 
        (day < 10 ? "0" : "") + std::to_string(day) + "-" + 
        (month < 10 ? "0" : "") + std::to_string(month) + "-" + 
        std::to_string(year);
    
    // Random publisher type (0: Local, 1: Foreign)
    int publisherType = std::rand() % 2;
    
    // Random language (0: Turkish, 1: English)
    int language = std::rand() % 2;
    
    // Random category from predefined list
    std::string categories[] = {"Fiction", "Science Fiction", "Fantasy", "Mystery", 
                            "Thriller", "Romance", "Historical Fiction", 
                            "Non-Fiction", "Biography", "Self-Help", "Dystopian"};
    std::string category = categories[std::rand() % 11];
    
    // Set the attributes for the new book
    newBook.setId(newId);
    newBook.setTitle(fulfilledBook.getTitle());
    newBook.setAuthor(fulfilledBook.getAuthor());
    newBook.setPageCount(pageCount);
    newBook.setPublicationDate(publicationDate);
    newBook.setPublisherType(publisherType);
    newBook.setLanguage(language);
    newBook.setCategory(category);
    newBook.setAddedDate(time(nullptr));
    
    // Add the new book to the library
    bookList.addBook(newBook);
    
    // Remove the request from the queue
    if (prev == nullptr) {
        // Request is at the front
        front = current->next;
        if (front == nullptr) {
            rear = nullptr;
        }
    } else {
        prev->next = current->next;
        if (current == rear) {
            rear = prev;
        }
    }
    
    delete current;
    size--;
    
    std::cout << "Request ID " << requestId << " fulfilled and added to library:\n";
    std::cout << "ID: " << newId
              << " | Title: " << newBook.getTitle()
              << " | Author: " << newBook.getAuthor()
              << " | Pages: " << pageCount
              << " | Publication Date: " << publicationDate
              << " | Publisher: " << newBook.getPublisherTypeText()
              << " | Language: " << newBook.getLanguageText()
              << " | Category: " << category
              << "\n";
    
    std::cout << "\nNote: The book has been added to the library. You'll need to use the Book Filters menu to see it in the tree view.\n";
}

void Queue::displayAllRequests() const {
    if (isEmpty()) {
        std::cout << "No book requests in queue.\n";
        return;
    }
    
    std::cout << "\n--- Book Requests in Queue ---\n";
    RequestQueueNode* current = front;
    
    while (current != nullptr) {
        std::cout << "Request ID: " << current->requestId
                  << " | Title: " << current->requestedBook.getTitle()
                  << " | Author: " << current->requestedBook.getAuthor()
                  << " | Priority: " << current->priority
                  << "\n";
        current = current->next;
    }
}

void Queue::requestAcademicBook(const Book& bookDetails) {
    // Academic books get higher priority (1)
    enqueue(bookDetails, 1);
    std::cout << "Academic book request added with high priority.\n";
}
