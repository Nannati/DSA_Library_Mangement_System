#pragma once

#include "Book.hpp"
#include "SinglyLinkedList.hpp"
#include <string>
#include <vector>

class BookStackNode {
public:
    Book data;
    BookStackNode* next;
    
    BookStackNode(const Book& book);
    ~BookStackNode();
};

class Stack {
private:
    BookStackNode* top;
    int size;
    std::vector<Book> returnedBooks;
    
public:
    Stack();
    ~Stack();
    
    void push(const Book& book);
    Book pop();
    Book peek() const;
    bool isEmpty() const;
    int getSize() const;
    
    void borrowBook(int bookId, const std::string& userId);
    void listBorrowedBooks() const;
    void returnBook(int bookId);
    void listReturnedBooks() const;
    const std::vector<Book>& getReturnedBooks() const;
    bool hasBookBeenReturned(int bookId) const;
};
