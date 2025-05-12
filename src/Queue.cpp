#include "../include/Queue.hpp"
#include <iostream>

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
    
    // If the request to fulfill is at the front
    if (front->requestId == requestId) {
        Book fulfilledBook = dequeue();
        std::cout << "Request ID " << requestId << " fulfilled: " 
                  << fulfilledBook.getTitle() << " by " << fulfilledBook.getAuthor() << "\n";
        return;
    }
    
    // Search for the request in the queue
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
    
    // Remove the request from the queue
    prev->next = current->next;
    
    // Update rear if removing the last node
    if (current == rear) {
        rear = prev;
    }
    
    Book fulfilledBook = current->requestedBook;
    delete current;
    size--;
    
    std::cout << "Request ID " << requestId << " fulfilled: " 
              << fulfilledBook.getTitle() << " by " << fulfilledBook.getAuthor() << "\n";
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
