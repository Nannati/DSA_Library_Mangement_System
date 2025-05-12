#pragma once

#include "Book.hpp"
#include <string>
#include <vector>

class User {
private:
    std::string id;
    std::string username;
    std::string password;
    std::string role;  // "Staff" or "User"
    std::vector<int> borrowedBookIds;
    std::vector<int> collectionBookIds;

public:
    // Constructors
    User();
    User(const std::string& id, const std::string& username, const std::string& password, const std::string& role);
    
    // Getters
    std::string getId() const;
    std::string getUsername() const;
    std::string getPassword() const;
    std::string getRole() const;
    std::vector<int> getBorrowedBookIds() const;
    std::vector<int> getCollectionBookIds() const;
    
    // Setters
    void setId(const std::string& id);
    void setUsername(const std::string& username);
    void setPassword(const std::string& password);
    void setRole(const std::string& role);
    
    // Methods
    bool isStaff() const;
    void borrowBook(int bookId);
    void returnBook(int bookId);
    void addToCollection(int bookId);
    void removeFromCollection(int bookId);
    bool hasBookInCollection(int bookId) const;
    bool hasBorrowedBook(int bookId) const;
};
