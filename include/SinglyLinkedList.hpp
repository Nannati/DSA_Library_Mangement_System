#pragma once

#include "Book.hpp"
#include <string>

class BookNode {
public:
    Book data;
    BookNode* next;
    
    BookNode(const Book& book);
    ~BookNode();
};

class SinglyLinkedList {
private:
    BookNode* head;
    int size;
    
public:
    SinglyLinkedList();
    ~SinglyLinkedList();
    
    bool bookIdExists(int id) const;
    void addBook(const Book& newBook);
    void editBookByTitle(const std::string& title, const Book& updatedBook);
    bool removeBookById(int id);
    void displayAllBooksWithTimestamps() const;
    Book* searchBookById(int id) const;
    int getTotalBookCount() const;
    void sortBooksByPageCount();
    void listOldestFiveBooks() const;
    void addDamageNoteToBook(int id, const std::string& damageNote);
    void listDamagedBooks() const;
    
    // Add accessor for head node
    BookNode* getHead() const { return head; }
};
