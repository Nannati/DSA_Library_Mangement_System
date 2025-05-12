#include "../include/Tree.hpp"
#include <iostream>
#include <ctime>
#include <algorithm>
#include <cmath>

BookTreeNode::BookTreeNode(const Book& book)
    : data(book), left(nullptr), right(nullptr) {}

BookTreeNode::~BookTreeNode() {}

Tree::Tree() : root(nullptr) {}

Tree::~Tree() {
    clear();
}

void Tree::insert(const Book& book) {
    insertNode(root, book);
}

void Tree::insertNode(BookTreeNode*& node, const Book& book) {
    if (node == nullptr) {
        node = new BookTreeNode(book);
    } else if (book.getId() < node->data.getId()) {
        insertNode(node->left, book);
    } else if (book.getId() > node->data.getId()) {
        insertNode(node->right, book);
    } else {
        // Book with same ID already exists, update it
        node->data = book;
    }
}

void Tree::inOrderTraversal(BookTreeNode* node, std::vector<Book>& books) const {
    if (node != nullptr) {
        inOrderTraversal(node->left, books);
        books.push_back(node->data);
        inOrderTraversal(node->right, books);
    }
}

void Tree::deleteNode(BookTreeNode*& node) {
    if (node != nullptr) {
        deleteNode(node->left);
        deleteNode(node->right);
        delete node;
        node = nullptr;
    }
}

void Tree::clear() {
    deleteNode(root);
}

void Tree::reportBorrowDuration(int threshold) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    std::cout << "\n--- Books Borrowed for " << threshold << " Days or More ---\n";
    bool foundLongBorrow = false;
    time_t now = time(nullptr);
    
    for (const auto& book : books) {
        if (!book.getIsAvailable()) {
            time_t borrowDate = book.getBorrowDate();
            int daysBorrowed = static_cast<int>((now - borrowDate) / (60 * 60 * 24));
            
            if (daysBorrowed >= threshold) {
                std::cout << "ID: " << book.getId()
                          << " | Title: " << book.getTitle()
                          << " | Borrower: " << book.getBorrowerId()
                          << " | Days Borrowed: " << daysBorrowed
                          << "\n";
                foundLongBorrow = true;
            }
        }
    }
    
    if (!foundLongBorrow) {
        std::cout << "No books have been borrowed for " << threshold << " days or more.\n";
    }
    
    std::cout << "\n--- Books Borrowed for Less Than " << threshold << " Days ---\n";
    bool foundShortBorrow = false;
    
    for (const auto& book : books) {
        if (!book.getIsAvailable()) {
            time_t borrowDate = book.getBorrowDate();
            int daysBorrowed = static_cast<int>((now - borrowDate) / (60 * 60 * 24));
            
            if (daysBorrowed < threshold) {
                std::cout << "ID: " << book.getId()
                          << " | Title: " << book.getTitle()
                          << " | Borrower: " << book.getBorrowerId()
                          << " | Days Borrowed: " << daysBorrowed
                          << "\n";
                foundShortBorrow = true;
            }
        }
    }
    
    if (!foundShortBorrow) {
        std::cout << "No books have been borrowed for less than " << threshold << " days.\n";
    }
}

void Tree::reportByPublicationYear(int year) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    std::cout << "\n--- Books Published Before " << year << " ---\n";
    bool foundOld = false;
    
    for (const auto& book : books) {
        if (book.getPublicationYear() < year) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Year: " << book.getPublicationYear()
                      << "\n";
            foundOld = true;
        }
    }
    
    if (!foundOld) {
        std::cout << "No books were published before " << year << ".\n";
    }
    
    std::cout << "\n--- Books Published In or After " << year << " ---\n";
    bool foundNew = false;
    
    for (const auto& book : books) {
        if (book.getPublicationYear() >= year) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Year: " << book.getPublicationYear()
                      << "\n";
            foundNew = true;
        }
    }
    
    if (!foundNew) {
        std::cout << "No books were published in or after " << year << ".\n";
    }
}

void Tree::reportOldBooksLongBorrowDuration(int year, int days) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    std::cout << "\n--- Old Books (" << year << " or earlier) with Long Borrow Duration (" << days << "+ days) ---\n";
    bool found = false;
    time_t now = time(nullptr);
    
    for (const auto& book : books) {
        if (!book.getIsAvailable() && book.getPublicationYear() <= year) {
            time_t borrowDate = book.getBorrowDate();
            int daysBorrowed = static_cast<int>((now - borrowDate) / (60 * 60 * 24));
            
            if (daysBorrowed >= days) {
                std::cout << "ID: " << book.getId()
                          << " | Title: " << book.getTitle()
                          << " | Year: " << book.getPublicationYear()
                          << " | Borrower: " << book.getBorrowerId()
                          << " | Days Borrowed: " << daysBorrowed
                          << "\n";
                found = true;
            }
        }
    }
    
    if (!found) {
        std::cout << "No old books have been borrowed for " << days << " days or more.\n";
    }
}

void Tree::filterByPublisher(bool isLocal) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available to filter.\n";
        return;
    }
    
    std::cout << "\n--- Books from " << (isLocal ? "Local" : "Foreign") << " Publishers ---\n";
    bool found = false;
    
    for (const auto& book : books) {
        if ((isLocal && book.getPublisherType() == 0) || (!isLocal && book.getPublisherType() == 2)) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Publisher: " << book.getPublisher()
                      << " | Type: " << book.getPublisherTypeText()
                      << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No books from " << (isLocal ? "local" : "foreign") << " publishers found.\n";
    }
}

void Tree::filterByLanguage(const std::string& language) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available to filter.\n";
        return;
    }
    
    std::cout << "\n--- Books in " << language << " Language ---\n";
    bool found = false;
    
    for (const auto& book : books) {
        std::string bookLanguage = book.getLanguageText();
        std::string inputLanguage = language;
        
        std::transform(bookLanguage.begin(), bookLanguage.end(), bookLanguage.begin(), 
            [](unsigned char c){ return std::tolower(c); });
        std::transform(inputLanguage.begin(), inputLanguage.end(), inputLanguage.begin(), 
            [](unsigned char c){ return std::tolower(c); });
        
        if (bookLanguage == inputLanguage) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Language: " << book.getLanguageText()
                      << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No books in " << language << " language found.\n";
    }
}

void Tree::filterByPageCount(int threshold) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available to filter.\n";
        return;
    }
    
    std::cout << "\n--- Books with Less Than " << threshold << " Pages ---\n";
    bool foundSmall = false;
    
    for (const auto& book : books) {
        if (book.getPageCount() < threshold) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Pages: " << book.getPageCount()
                      << "\n";
            foundSmall = true;
        }
    }
    
    if (!foundSmall) {
        std::cout << "No books with less than " << threshold << " pages found.\n";
    }
    
    std::cout << "\n--- Books with " << threshold << " or More Pages ---\n";
    bool foundLarge = false;
    
    for (const auto& book : books) {
        if (book.getPageCount() >= threshold) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Pages: " << book.getPageCount()
                      << "\n";
            foundLarge = true;
        }
    }
    
    if (!foundLarge) {
        std::cout << "No books with " << threshold << " or more pages found.\n";
    }
}
