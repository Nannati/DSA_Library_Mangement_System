#include "../include/DoublyLinkedList.hpp"
#include <iostream>
#include <iomanip>

// Add a helper method to display a single book in table format
void displayBookInfo(const Book& book) {
    std::cout << "\n+-------+----------------------+----------------------+--------+----------+----------------+----------------+------------+-------------+-------------+\n";
    std::cout << "| ID    | Title                | Author               | Pages  | Year     | Pub Date       | Publisher      | Type       | Language    | Available   |\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------+----------------+----------------+------------+-------------+-------------+\n";
    
    std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
              << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
              << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
              << std::setw(6) << book.getPageCount() << " | "
              << std::setw(8) << book.getPublicationYear() << " | "
              << std::setw(14) << book.getPublicationDate() << " | "
              << std::setw(14) << (book.getPublisher().length() > 12 ? book.getPublisher().substr(0, 11) + "..." : book.getPublisher()) << " | "
              << std::setw(10) << book.getPublisherTypeText() << " | "
              << std::setw(11) << book.getLanguageText() << " | "
              << std::setw(11) << (book.getIsAvailable() ? "Yes" : "No") << " |\n";
    
    std::cout << "+-------+----------------------+----------------------+--------+----------+----------------+----------------+------------+-------------+-------------+\n";
}

CommentNode::CommentNode(int bookId, const std::string& comment)
    : bookId(bookId), comment(comment), next(nullptr), prev(nullptr) {}

CommentNode::~CommentNode() {}

UserBookNode::UserBookNode(const Book& book, bool hasRead)
    : data(book), hasRead(hasRead), next(nullptr), prev(nullptr) {}

UserBookNode::~UserBookNode() {}

DoublyLinkedList::DoublyLinkedList()
    : commentHead(nullptr), collectionHead(nullptr), commentSize(0), collectionSize(0), collectionExists(false) {}

DoublyLinkedList::~DoublyLinkedList() {
    // Clean up comments
    CommentNode* currentComment = commentHead;
    while (currentComment != nullptr) {
        CommentNode* next = currentComment->next;
        delete currentComment;
        currentComment = next;
    }
    
    // Clean up collection
    UserBookNode* currentBook = collectionHead;
    while (currentBook != nullptr) {
        UserBookNode* next = currentBook->next;
        delete currentBook;
        currentBook = next;
    }
}

void DoublyLinkedList::addCommentToBook(int bookId, const std::string& comment) {
    CommentNode* newComment = new CommentNode(bookId, comment);
    
    if (commentHead == nullptr) {
        commentHead = newComment;
    } else {
        CommentNode* current = commentHead;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newComment;
        newComment->prev = current;
    }
    
    commentSize++;
    std::cout << "Comment added successfully!\n";
}

void DoublyLinkedList::displayCommentsForBook(int bookId) const {
    if (commentHead == nullptr) {
        std::cout << "No comments found.\n";
        return;
    }
    
    std::cout << "\n--- Comments for Book ID " << bookId << " ---\n";
    CommentNode* current = commentHead;
    bool foundComments = false;
    
    while (current != nullptr) {
        if (current->bookId == bookId) {
            std::cout << "- " << current->comment << "\n";
            foundComments = true;
        }
        current = current->next;
    }
    
    if (!foundComments) {
        std::cout << "No comments found for this book.\n";
    }
}

void DoublyLinkedList::removeCommentForBook(int bookId, const std::string& comment) {
    if (commentHead == nullptr) {
        std::cout << "No comments found.\n";
        return;
    }
    
    // If the comment to remove is the head
    if (commentHead->bookId == bookId && commentHead->comment == comment) {
        CommentNode* temp = commentHead;
        commentHead = commentHead->next;
        if (commentHead != nullptr) {
            commentHead->prev = nullptr;
        }
        delete temp;
        commentSize--;
        std::cout << "Comment removed successfully!\n";
        return;
    }
    
    // Search for the comment in the list
    CommentNode* current = commentHead;
    while (current != nullptr) {
        if (current->bookId == bookId && current->comment == comment) {
            // Update the next node's prev pointer
            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }
            
            // Update the previous node's next pointer
            if (current->prev != nullptr) {
                current->prev->next = current->next;
            }
            
            delete current;
            commentSize--;
            std::cout << "Comment removed successfully!\n";
            return;
        }
        current = current->next;
    }
    
    std::cout << "Comment not found.\n";
}

bool DoublyLinkedList::createUserCollection() {
    if (collectionExists) {
        std::cout << "Collection already exists!\n";
        return false;
    }
    
    collectionExists = true;
    std::cout << "User collection created successfully!\n";
    return true;
}

void DoublyLinkedList::addBookToCollection(const Book& book) {
    if (!collectionExists) {
        std::cout << "Please create a collection first.\n";
        return;
    }
    
    // Check if book already exists in collection
    UserBookNode* current = collectionHead;
    while (current != nullptr) {
        if (current->data.getId() == book.getId()) {
            std::cout << "Book already exists in your collection.\n";
            return;
        }
        current = current->next;
    }
    
    // Add new book to collection
    UserBookNode* newBook = new UserBookNode(book);
    
    if (collectionHead == nullptr) {
        collectionHead = newBook;
    } else {
        UserBookNode* current = collectionHead;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newBook;
        newBook->prev = current;
    }
    
    collectionSize++;
    std::cout << "Book added to collection successfully!\n";
}

void DoublyLinkedList::updateReadStatus(int bookId, bool hasRead) {
    if (!collectionExists) {
        std::cout << "Please create a collection first.\n";
        return;
    }
    
    UserBookNode* current = collectionHead;
    while (current != nullptr) {
        if (current->data.getId() == bookId) {
            current->hasRead = hasRead;
            std::cout << "Read status updated successfully!\n";
            return;
        }
        current = current->next;
    }
    
    std::cout << "Book not found in your collection.\n";
}

bool DoublyLinkedList::removeBookFromCollection(int bookId) {
    if (!collectionExists || collectionHead == nullptr) {
        std::cout << "Collection is empty or doesn't exist.\n";
        return false;
    }
    
    // If the book to remove is the head
    if (collectionHead->data.getId() == bookId) {
        UserBookNode* temp = collectionHead;
        collectionHead = collectionHead->next;
        if (collectionHead != nullptr) {
            collectionHead->prev = nullptr;
        }
        delete temp;
        collectionSize--;
        std::cout << "Book removed from collection successfully!\n";
        return true;
    }
    
    // Search for the book in the list
    UserBookNode* current = collectionHead;
    while (current != nullptr) {
        if (current->data.getId() == bookId) {
            // Update the next node's prev pointer
            if (current->next != nullptr) {
                current->next->prev = current->prev;
            }
            
            // Update the previous node's next pointer
            if (current->prev != nullptr) {
                current->prev->next = current->next;
            }
            
            delete current;
            collectionSize--;
            std::cout << "Book removed from collection successfully!\n";
            return true;
        }
        current = current->next;
    }
    
    std::cout << "Book not found in your collection.\n";
    return false;
}

void DoublyLinkedList::displayUserCollection() const {
    if (!collectionExists || collectionHead == nullptr) {
        std::cout << "Collection is empty or doesn't exist.\n";
        return;
    }
    
    std::cout << "\n--- User Collection ---\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+------------+-------------+----------+\n";
    std::cout << "| ID    | Title                | Author               | Publisher      | Pub Date       | Type       | Language    | Status   |\n";
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+------------+-------------+----------+\n";
    
    UserBookNode* current = collectionHead;
    while (current != nullptr) {
        std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                  << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                  << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                  << std::setw(14) << (current->data.getPublisher().length() > 12 ? current->data.getPublisher().substr(0, 11) + "..." : current->data.getPublisher()) << " | "
                  << std::setw(14) << current->data.getPublicationDate() << " | "
                  << std::setw(10) << current->data.getPublisherTypeText() << " | "
                  << std::setw(11) << current->data.getLanguageText() << " | "
                  << std::setw(8) << (current->hasRead ? "Read" : "Unread") << " |\n";
        current = current->next;
    }
    
    std::cout << "+-------+----------------------+----------------------+----------------+----------------+------------+-------------+----------+\n";
}

bool DoublyLinkedList::hasCollectionBeenCreated() const {
    return collectionExists;
}
