#pragma once

#include "Book.hpp"
#include <string>
#include <vector>

const int TABLE_SIZE = 100;

class HashNode {
public:
    int key;
    Book book;
    int rating;
    HashNode* next;
    
    HashNode(int key, const Book& book, int rating = 0);
    ~HashNode();
};

class HashTable {
private:
    HashNode* table[TABLE_SIZE];
    
    int hashFunction(int key) const;
    
public:
    HashTable();
    ~HashTable();
    
    void insert(int key, const Book& book);
    Book* search(int key);
    bool remove(int key);
    
    // Staff Interface Methods
    void listHighlyRatedBooks(float threshold = 4.0) const;
    
    // User Interface Methods
    void addBookRating(int bookId, int rating);
    void listBookRatings() const;
    void recommendSimilarBooks(int bookId) const;
};
