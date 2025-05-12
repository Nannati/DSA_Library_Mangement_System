#pragma once

#include "Book.hpp"
#include "Stack.hpp"
#include <string>

class CircularBookNode {
public:
    Book data;
    CircularBookNode* next;
    
    CircularBookNode(const Book& book);
    ~CircularBookNode();
};

class CircularLinkedList {
private:
    CircularBookNode* head;
    int size;
    
public:
    CircularLinkedList();
    ~CircularLinkedList();
    
    void addBook(const Book& book);
    void transferFromStack(class Stack& stack);
    void generateBorrowedBooksReport(class Stack& stack);
    void generateReturnedBooksReport(class Stack& stack);
    void listAvailableBooks(class Stack& stack);
    bool isEmpty() const;
    int getSize() const;
};
