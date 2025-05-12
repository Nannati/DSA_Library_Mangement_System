#pragma once

#include "Book.hpp"
#include <string>
#include <vector>

class CommentNode {
public:
    int bookId;
    std::string comment;
    CommentNode* next;
    CommentNode* prev;
    
    CommentNode(int bookId, const std::string& comment);
    ~CommentNode();
};

class UserBookNode {
public:
    Book data;
    bool hasRead;
    UserBookNode* next;
    UserBookNode* prev;
    
    UserBookNode(const Book& book, bool hasRead = false);
    ~UserBookNode();
};

class DoublyLinkedList {
private:
    CommentNode* commentHead;
    UserBookNode* collectionHead;
    int commentSize;
    int collectionSize;
    bool collectionExists;
    
public:
    DoublyLinkedList();
    ~DoublyLinkedList();
    
    // Comment methods
    void addCommentToBook(int bookId, const std::string& comment);
    void displayCommentsForBook(int bookId) const;
    void removeCommentForBook(int bookId, const std::string& comment);
    
    // Collection methods
    bool createUserCollection();
    void addBookToCollection(const Book& book);
    void updateReadStatus(int bookId, bool hasRead);
    bool removeBookFromCollection(int bookId);
    void displayUserCollection() const;
    bool hasCollectionBeenCreated() const;
};
