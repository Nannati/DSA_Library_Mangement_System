#include "../include/User.hpp"
#include <algorithm>

User::User() : id(""), username(""), password(""), role("User") {}

User::User(const std::string& id, const std::string& username, const std::string& password, const std::string& role)
    : id(id), username(username), password(password), role(role) {}

// Getters
std::string User::getId() const { return id; }
std::string User::getUsername() const { return username; }
std::string User::getPassword() const { return password; }
std::string User::getRole() const { return role; }
std::vector<int> User::getBorrowedBookIds() const { return borrowedBookIds; }
std::vector<int> User::getCollectionBookIds() const { return collectionBookIds; }

// Setters
void User::setId(const std::string& id) { this->id = id; }
void User::setUsername(const std::string& username) { this->username = username; }
void User::setPassword(const std::string& password) { this->password = password; }
void User::setRole(const std::string& role) { this->role = role; }

// Methods
bool User::isStaff() const {
    return role == "Staff";
}

void User::borrowBook(int bookId) {
    if (!hasBorrowedBook(bookId)) {
        borrowedBookIds.push_back(bookId);
    }
}

void User::returnBook(int bookId) {
    auto it = std::find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId);
    if (it != borrowedBookIds.end()) {
        borrowedBookIds.erase(it);
    }
}

void User::addToCollection(int bookId) {
    if (!hasBookInCollection(bookId)) {
        collectionBookIds.push_back(bookId);
    }
}

void User::removeFromCollection(int bookId) {
    auto it = std::find(collectionBookIds.begin(), collectionBookIds.end(), bookId);
    if (it != collectionBookIds.end()) {
        collectionBookIds.erase(it);
    }
}

bool User::hasBookInCollection(int bookId) const {
    return std::find(collectionBookIds.begin(), collectionBookIds.end(), bookId) != collectionBookIds.end();
}

bool User::hasBorrowedBook(int bookId) const {
    return std::find(borrowedBookIds.begin(), borrowedBookIds.end(), bookId) != borrowedBookIds.end();
}
