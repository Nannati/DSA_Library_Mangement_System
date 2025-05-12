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
    void generateBorrowedBooksReport() const;
    void generateReturnedBooksReport() const;
    void listAvailableBooks() const;
    bool isEmpty() const;
    int getSize() const;
};
