#pragma once

#include "Book.hpp"
#include <string>

class RequestQueueNode {
public:
    int requestId;
    Book requestedBook;
    int priority;
    RequestQueueNode* next;
    
    RequestQueueNode(int requestId, const Book& requestedBook, int priority = 0);
    ~RequestQueueNode();
};

class Queue {
private:
    RequestQueueNode* front;
    RequestQueueNode* rear;
    int size;
    int nextRequestId;
    
public:
    Queue();
    ~Queue();
    
    void enqueue(const Book& requestedBook, int priority = 0);
    Book dequeue();
    Book peek() const;
    bool isEmpty() const;
    int getSize() const;
    
    void fulfillBookRequest(int requestId);
    void displayAllRequests() const;
    void requestAcademicBook(const Book& bookDetails);
};
