#include "../include/HashTable.hpp"
#include <iostream>
#include <map>

HashNode::HashNode(int key, const Book& book, int rating)
    : key(key), book(book), rating(rating), next(nullptr) {}

HashNode::~HashNode() {}

HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table[i];
        while (current != nullptr) {
            HashNode* next = current->next;
            delete current;
            current = next;
        }
        table[i] = nullptr;
    }
}

int HashTable::hashFunction(int key) const {
    return key % TABLE_SIZE;
}

void HashTable::insert(int key, const Book& book) {
    int hashIndex = hashFunction(key);
    
    HashNode* newNode = new HashNode(key, book);
    
    // If bucket is empty
    if (table[hashIndex] == nullptr) {
        table[hashIndex] = newNode;
    }
    // If key already exists, update the book
    else {
        HashNode* current = table[hashIndex];
        HashNode* prev = nullptr;
        
        while (current != nullptr && current->key != key) {
            prev = current;
            current = current->next;
        }
        
        if (current != nullptr && current->key == key) {
            // Key found, update book
            current->book = book;
            delete newNode; // Delete the new node as we don't need it
        } else {
            // Key not found, add to end of chain
            prev->next = newNode;
        }
    }
}

Book* HashTable::search(int key) {
    int hashIndex = hashFunction(key);
    HashNode* current = table[hashIndex];
    
    while (current != nullptr) {
        if (current->key == key) {
            return &(current->book);
        }
        current = current->next;
    }
    
    return nullptr;
}

bool HashTable::remove(int key) {
    int hashIndex = hashFunction(key);
    HashNode* current = table[hashIndex];
    HashNode* prev = nullptr;
    
    while (current != nullptr && current->key != key) {
        prev = current;
        current = current->next;
    }
    
    if (current == nullptr) {
        return false;
    }
    
    if (prev == nullptr) {
        // First node in bucket
        table[hashIndex] = current->next;
    } else {
        prev->next = current->next;
    }
    
    delete current;
    return true;
}

void HashTable::listHighlyRatedBooks(float threshold) const {
    std::cout << "\n--- Highly Rated Books (Rating >= " << threshold << ") ---\n";
    bool found = false;
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table[i];
        
        while (current != nullptr) {
            if (current->rating >= threshold) {
                std::cout << "ID: " << current->key
                          << " | Title: " << current->book.getTitle()
                          << " | Author: " << current->book.getAuthor()
                          << " | Rating: " << current->rating
                          << "\n";
                found = true;
            }
            current = current->next;
        }
    }
    
    if (!found) {
        std::cout << "No books with rating " << threshold << " or higher found.\n";
    }
}

void HashTable::addBookRating(int bookId, int rating) {
    if (rating < 1 || rating > 5) {
        std::cout << "Invalid rating. Please rate from 1 to 5.\n";
        return;
    }
    
    int hashIndex = hashFunction(bookId);
    HashNode* current = table[hashIndex];
    
    while (current != nullptr) {
        if (current->key == bookId) {
            current->rating = rating;
            std::cout << "Rating added successfully!\n";
            return;
        }
        current = current->next;
    }
    
    std::cout << "Book not found in the hash table.\n";
}

void HashTable::listBookRatings() const {
    std::cout << "\n--- Book Ratings ---\n";
    bool found = false;
    
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* current = table[i];
        
        while (current != nullptr) {
            if (current->rating > 0) {
                std::cout << "ID: " << current->key
                          << " | Title: " << current->book.getTitle()
                          << " | Rating: " << current->rating
                          << "\n";
                found = true;
            }
            current = current->next;
        }
    }
    
    if (!found) {
        std::cout << "No rated books found.\n";
    }
}

void HashTable::recommendSimilarBooks(int bookId) const {
    Book* targetBook = nullptr;
    int hashIndex = hashFunction(bookId);
    HashNode* current = table[hashIndex];
    
    // Find the target book
    while (current != nullptr) {
        if (current->key == bookId) {
            targetBook = &(current->book);
            break;
        }
        current = current->next;
    }
    
    if (targetBook == nullptr) {
        std::cout << "Book not found in the hash table.\n";
        return;
    }
    
    std::string targetCategory = targetBook->getCategory();
    std::cout << "\n--- Similar Books to '" << targetBook->getTitle() << "' (Category: " << targetCategory << ") ---\n";
    bool found = false;
    
    // Create a map to store books by rating
    std::map<int, std::vector<Book>, std::greater<int>> booksByRating;
    
    // Find books in the same category
    for (int i = 0; i < TABLE_SIZE; i++) {
        current = table[i];
        
        while (current != nullptr) {
            if (current->key != bookId && current->book.getCategory() == targetCategory) {
                booksByRating[current->rating].push_back(current->book);
                found = true;
            }
            current = current->next;
        }
    }
    
    if (!found) {
        std::cout << "No similar books found in the same category.\n";
        return;
    }
    
    // Display books sorted by rating (highest first)
    for (const auto& ratingPair : booksByRating) {
        for (const auto& book : ratingPair.second) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Rating: " << ratingPair.first
                      << "\n";
        }
    }
}
