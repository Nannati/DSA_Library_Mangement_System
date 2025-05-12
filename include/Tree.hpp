#pragma once

#include "Book.hpp"
#include <string>
#include <vector>

class BookTreeNode {
public:
    Book data;
    BookTreeNode* left;
    BookTreeNode* right;
    
    BookTreeNode(const Book& book);
    ~BookTreeNode();
};

class Tree {
private:
    BookTreeNode* root;
    
    // Helper methods
    void insertNode(BookTreeNode*& node, const Book& book);
    void inOrderTraversal(BookTreeNode* node, std::vector<Book>& books) const;
    void deleteNode(BookTreeNode*& node);
    
public:
    Tree();
    ~Tree();
    
    void insert(const Book& book);
    void clear();
    
    // Staff Interface Methods
    void reportBorrowDuration(int threshold = 30, int filterOption = 2) const;
    void reportByPublicationYear(int year = 1950, int filterOption = 2) const;
    void reportOldBooksLongBorrowDuration(int year = 1950, int days = 30) const;
    
    // User Interface Methods
    void filterByPublisher(bool isLocal) const;
    void filterByLanguage(const std::string& language) const;
    void filterByPageCount(int threshold = 1000) const;
};
