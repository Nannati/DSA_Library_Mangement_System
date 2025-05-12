#include "../include/Tree.hpp"
#include "../include/SinglyLinkedList.hpp"
#include <iostream>
#include <iomanip>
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

void Tree::reportBorrowDuration(int threshold, int filterOption) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    time_t now = time(nullptr);
    
    // Show books borrowed for threshold days or more (filterOption = 1 or 2)
    if (filterOption == 1 || filterOption == 2) {
        std::cout << "\n--- Books Borrowed for " << threshold << " Days or More ---\n";
        std::cout << "+-------+----------------------+----------------------+----------------+-------------------+\n";
        std::cout << "| ID    | Title                | Author               | Days Borrowed  | Borrower          |\n";
        std::cout << "+-------+----------------------+----------------------+----------------+-------------------+\n";
        
        bool foundLongBorrow = false;
        
        for (const auto& book : books) {
            if (!book.getIsAvailable()) {
                time_t borrowDate = book.getBorrowDate();
                int daysBorrowed = static_cast<int>((now - borrowDate) / (60 * 60 * 24));
                
                if (daysBorrowed >= threshold) {
                    std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                              << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                              << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                              << std::setw(14) << daysBorrowed << " | "
                              << std::setw(17) << book.getBorrowerId() << " |\n";
                    foundLongBorrow = true;
                }
            }
        }
        
        std::cout << "+-------+----------------------+----------------------+----------------+-------------------+\n";
        
        if (!foundLongBorrow) {
            std::cout << "No books have been borrowed for " << threshold << " days or more.\n";
        }
    }
    
    // Show books borrowed for less than threshold days (filterOption = 0 or 2)
    if (filterOption == 0 || filterOption == 2) {
        std::cout << "\n--- Books Borrowed for Less Than " << threshold << " Days ---\n";
        std::cout << "+-------+----------------------+----------------------+----------------+-------------------+\n";
        std::cout << "| ID    | Title                | Author               | Days Borrowed  | Borrower          |\n";
        std::cout << "+-------+----------------------+----------------------+----------------+-------------------+\n";
        
        bool foundShortBorrow = false;
        
        for (const auto& book : books) {
            if (!book.getIsAvailable()) {
                time_t borrowDate = book.getBorrowDate();
                int daysBorrowed = static_cast<int>((now - borrowDate) / (60 * 60 * 24));
                
                if (daysBorrowed < threshold) {
                    std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                              << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                              << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                              << std::setw(14) << daysBorrowed << " | "
                              << std::setw(17) << book.getBorrowerId() << " |\n";
                    foundShortBorrow = true;
                }
            }
        }
        
        std::cout << "+-------+----------------------+----------------------+----------------+-------------------+\n";
        
        if (!foundShortBorrow) {
            std::cout << "No books have been borrowed for less than " << threshold << " days.\n";
        }
    }
}

void Tree::reportByPublicationYear(int year, int filterOption) const {
    std::vector<Book> books;
    inOrderTraversal(root, books);
    
    if (books.empty()) {
        std::cout << "No books available for report.\n";
        return;
    }
    
    // Show books published before the specified year (filterOption = 0 or 2)
    if (filterOption == 0 || filterOption == 2) {
        std::cout << "\n--- Books Published Before " << year << " ---\n";
        std::cout << "+-------+----------------------+----------------------+----------------+----------------+\n";
        std::cout << "| ID    | Title                | Author               | Year           | Type           |\n";
        std::cout << "+-------+----------------------+----------------------+----------------+----------------+\n";
        
        bool foundOld = false;
        
        for (const auto& book : books) {
            // Extract year from publication date (DD-MM-YYYY)
            std::string dateStr = book.getPublicationDate();
            int pubYear = 0;
            if (dateStr.length() >= 10) {
                pubYear = std::stoi(dateStr.substr(6, 4));
            }
            
            if (pubYear < year) {
                std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                          << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                          << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                          << std::setw(14) << pubYear << " | "
                          << std::setw(14) << book.getPublisherTypeText() << " |\n";
                foundOld = true;
            }
        }
        
        std::cout << "+-------+----------------------+----------------------+----------------+----------------+\n";
        
        if (!foundOld) {
            std::cout << "No books were published before " << year << ".\n";
        }
    }
    
    // Show books published in or after the specified year (filterOption = 1 or 2)
    if (filterOption == 1 || filterOption == 2) {
        std::cout << "\n--- Books Published In or After " << year << " ---\n";
        std::cout << "+-------+----------------------+----------------------+----------------+----------------+\n";
        std::cout << "| ID    | Title                | Author               | Year           | Type           |\n";
        std::cout << "+-------+----------------------+----------------------+----------------+----------------+\n";
        
        bool foundNew = false;
        
        for (const auto& book : books) {
            // Extract year from publication date (DD-MM-YYYY)
            std::string dateStr = book.getPublicationDate();
            int pubYear = 0;
            if (dateStr.length() >= 10) {
                pubYear = std::stoi(dateStr.substr(6, 4));
            }
            
            if (pubYear >= year) {
                std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                          << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                          << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                          << std::setw(14) << pubYear << " | "
                          << std::setw(14) << book.getPublisherTypeText() << " |\n";
                foundNew = true;
            }
        }
        
        std::cout << "+-------+----------------------+----------------------+----------------+----------------+\n";
        
        if (!foundNew) {
            std::cout << "No books were published in or after the year " << year << ".\n";
        }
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
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+\n";
    std::cout << "| ID    | Title                | Author               | Year           | Days Borrowed  | Borrower          |\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+\n";
    
    bool found = false;
    time_t now = time(nullptr);
    
    for (const auto& book : books) {
        // Extract year from publication date (DD-MM-YYYY)
        std::string dateStr = book.getPublicationDate();
        int pubYear = 0;
        if (dateStr.length() >= 10) {
            pubYear = std::stoi(dateStr.substr(6, 4));
        }
        
        if (!book.getIsAvailable() && pubYear <= year) {
            time_t borrowDate = book.getBorrowDate();
            int daysBorrowed = static_cast<int>((now - borrowDate) / (60 * 60 * 24));
            
            if (daysBorrowed >= days) {
                std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                          << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                          << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                          << std::setw(14) << pubYear << " | "
                          << std::setw(14) << daysBorrowed << " | "
                          << std::setw(17) << book.getBorrowerId() << " |\n";
                found = true;
            }
        }
    }
    
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+-------------------+\n";
    
    if (!found) {
        std::cout << "No old books have been borrowed for " << days << " days or more.\n";
    }
}

// Forward declaration of the global bookList
extern SinglyLinkedList bookList;

void Tree::filterByPublisher(bool isLocal) const {
    // Get books from the global book list or the tree
    std::vector<Book> books;
    
    // If we don't have books in the tree, try to get books from the global list
    if (root == nullptr) {
        BookNode* current = bookList.getHead();
        while (current != nullptr) {
            books.push_back(current->data);
            current = current->next;
        }
    } else {
        inOrderTraversal(root, books);
    }
    
    if (books.empty()) {
        std::cout << "No books available to filter.\n";
        return;
    }
    
    // The isLocal parameter is true for Local (0) publishers, false for Foreign (1) publishers
    int publisherTypeToMatch = isLocal ? 0 : 1; // 0 for Local, 1 for Foreign
    std::string publisherTypeText = isLocal ? "Local" : "Foreign";
    
    std::cout << "\n--- Books from " << publisherTypeText << " Publishers ---\n";
    bool found = false;
    
    for (const auto& book : books) {
        if (book.getPublisherType() == publisherTypeToMatch) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Type: " << book.getPublisherTypeText()
                      << " | Language: " << book.getLanguageText()
                      << " | Pages: " << book.getPageCount()
                      << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No books from " << publisherTypeText << " publishers found.\n";
    }
}

void Tree::filterByLanguage(const std::string& languageInput) const {
    // Get books from the global book list or the tree
    std::vector<Book> books;
    
    // If we don't have books in the tree, try to get books from the global list
    if (root == nullptr) {
        BookNode* current = bookList.getHead();
        while (current != nullptr) {
            books.push_back(current->data);
            current = current->next;
        }
    } else {
        inOrderTraversal(root, books);
    }
    
    if (books.empty()) {
        std::cout << "No books available to filter.\n";
        return;
    }
    
    // Check if input is a number (0 or 1) or a language name
    int languageCode = -1;
    try {
        languageCode = std::stoi(languageInput);
    } catch (const std::exception&) {
        // Not a number, assume it's a language name
    }
    
    bool found = false;
    std::string languageToFind;
    
    if (languageCode == 0 || languageCode == 1) {
        // Use language code (0 for Turkish, 1 for English)
        std::cout << "\n--- Books in " << (languageCode == 0 ? "Turkish" : "English") << " Language ---\n";
        
        for (const auto& book : books) {
            if (book.getLanguage() == languageCode) {
                std::cout << "ID: " << book.getId()
                          << " | Title: " << book.getTitle()
                          << " | Author: " << book.getAuthor()
                          << " | Language: " << book.getLanguageText()
                          << " | Type: " << book.getPublisherTypeText()
                          << " | Pages: " << book.getPageCount()
                          << "\n";
                found = true;
            }
        }
        
        if (!found) {
            std::cout << "No books in " << (languageCode == 0 ? "Turkish" : "English") << " language found.\n";
        }
    } else {
        // Use language name string comparison
        std::string inputLanguage = languageInput;
        std::transform(inputLanguage.begin(), inputLanguage.end(), inputLanguage.begin(), 
            [](unsigned char c){ return std::tolower(c); });
        
        std::cout << "\n--- Books in " << languageInput << " Language ---\n";
        
        for (const auto& book : books) {
            std::string bookLanguage = book.getLanguageText();
            std::transform(bookLanguage.begin(), bookLanguage.end(), bookLanguage.begin(), 
                [](unsigned char c){ return std::tolower(c); });
            
            if (bookLanguage == inputLanguage) {
                std::cout << "ID: " << book.getId()
                          << " | Title: " << book.getTitle()
                          << " | Author: " << book.getAuthor()
                          << " | Language: " << book.getLanguageText()
                          << " | Type: " << book.getPublisherTypeText()
                          << " | Pages: " << book.getPageCount()
                          << "\n";
                found = true;
            }
        }
        
        if (!found) {
            std::cout << "No books in " << languageInput << " language found.\n";
        }
    }
}

void Tree::filterByPageCount(int option) const {
    // Get books from the global book list or the tree
    std::vector<Book> books;
    
    // If we don't have books in the tree, try to get books from the global list
    if (root == nullptr) {
        BookNode* current = bookList.getHead();
        while (current != nullptr) {
            books.push_back(current->data);
            current = current->next;
        }
    } else {
        inOrderTraversal(root, books);
    }
    
    if (books.empty()) {
        std::cout << "No books available to filter.\n";
        return;
    }
    
    int minPages = 0;
    int maxPages = std::numeric_limits<int>::max();
    std::string rangeDescription;
    
    // Handle page count range options
    switch (option) {
        case 1: // 0-250 pages
            minPages = 0;
            maxPages = 250;
            rangeDescription = "0-250";
            break;
        case 2: // 251-500 pages
            minPages = 251;
            maxPages = 500;
            rangeDescription = "251-500";
            break;
        case 3: // 501-750 pages
            minPages = 501;
            maxPages = 750;
            rangeDescription = "501-750";
            break;
        case 4: // 751-1000 pages
            minPages = 751;
            maxPages = 1000;
            rangeDescription = "751-1000";
            break;
        case 5: // More than 1000 pages
            minPages = 1001;
            maxPages = std::numeric_limits<int>::max();
            rangeDescription = "More than 1000";
            break;
        default:
            minPages = 0;
            maxPages = 1000;
            rangeDescription = "0-1000";
            break;
    }
    
    std::cout << "\n--- Books with " << rangeDescription << " Pages ---\n";
    bool found = false;
    
    for (const auto& book : books) {
        int pages = book.getPageCount();
        if (pages >= minPages && pages <= maxPages) {
            std::cout << "ID: " << book.getId()
                      << " | Title: " << book.getTitle()
                      << " | Author: " << book.getAuthor()
                      << " | Pages: " << book.getPageCount()
                      << " | Type: " << book.getPublisherTypeText()
                      << " | Language: " << book.getLanguageText()
                      << "\n";
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No books with " << rangeDescription << " pages found.\n";
    }
}
