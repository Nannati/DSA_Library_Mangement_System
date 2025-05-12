#include "../include/SinglyLinkedList.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

BookNode::BookNode(const Book& book) : data(book), next(nullptr) {}

BookNode::~BookNode() {}

SinglyLinkedList::SinglyLinkedList() : head(nullptr), size(0) {}

SinglyLinkedList::~SinglyLinkedList() {
    BookNode* current = head;
    while (current != nullptr) {
        BookNode* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    size = 0;
}

bool SinglyLinkedList::bookIdExists(int id) const {
    BookNode* current = head;
    while (current != nullptr) {
        if (current->data.getId() == id) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void SinglyLinkedList::addBook(const Book& newBook) {
    // Check if the book ID already exists
    if (bookIdExists(newBook.getId())) {
        std::cout << "Error: A book with ID " << newBook.getId() << " already exists.\n";
        return;
    }
    
    BookNode* newNode = new BookNode(newBook);
    
    if (head == nullptr) {
        head = newNode;
    } else {
        BookNode* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    
    size++;
    std::cout << "Book added successfully!\n";
}

void SinglyLinkedList::editBookByTitle(const std::string& title, const Book& updatedBook) {
    BookNode* current = head;
    bool found = false;
    
    while (current != nullptr) {
        if (current->data.getTitle() == title) {
            // Keep the original ID and added date
            int originalId = current->data.getId();
            time_t originalAddedDate = current->data.getAddedDate();
            
            current->data = updatedBook;
            current->data.setId(originalId);
            current->data.setAddedDate(originalAddedDate);
            
            found = true;
            std::cout << "Book updated successfully!\n";
            break;
        }
        current = current->next;
    }
    
    if (!found) {
        std::cout << "Book with title '" << title << "' not found.\n";
    }
}

bool SinglyLinkedList::removeBookById(int id) {
    if (head == nullptr) {
        std::cout << "Library is empty.\n";
        return false;
    }
    
    if (head->data.getId() == id) {
        BookNode* temp = head;
        head = head->next;
        delete temp;
        size--;
        std::cout << "Book removed successfully!\n";
        return true;
    }
    
    BookNode* current = head;
    while (current->next != nullptr && current->next->data.getId() != id) {
        current = current->next;
    }
    
    if (current->next == nullptr) {
        std::cout << "Book with ID " << id << " not found.\n";
        return false;
    }
    
    BookNode* temp = current->next;
    current->next = temp->next;
    delete temp;
    size--;
    std::cout << "Book removed successfully!\n";
    return true;
}

void SinglyLinkedList::displayAllBooksWithTimestamps() const {
    if (head == nullptr) {
        std::cout << "Library is empty.\n";
        return;
    }
    
    std::cout << "\n+-------+----------------------+----------------------+--------+----------------+------------+-------------+-------------+\n";
    std::cout << "| ID    | Title                | Author               | Pages  | Pub Date       | Type       | Language    | Available   |\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+------------+-------------+-------------+\n";
    
    BookNode* current = head;
    while (current != nullptr) {
        std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                  << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                  << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                  << std::setw(6) << current->data.getPageCount() << " | "
                  << std::setw(14) << current->data.getPublicationDate() << " | "
                  << std::setw(10) << current->data.getPublisherTypeText() << " | "
                  << std::setw(11) << current->data.getLanguageText() << " | "
                  << std::setw(11) << (current->data.getIsAvailable() ? "Yes" : "No") << " |\n";
        current = current->next;
    }
    
    std::cout << "+-------+----------------------+----------------------+--------+----------------+------------+-------------+-------------+\n";
}

Book* SinglyLinkedList::searchBookById(int id) const {
    BookNode* current = head;
    while (current != nullptr) {
        if (current->data.getId() == id) {
            return &(current->data);
        }
        current = current->next;
    }
    return nullptr;
}

int SinglyLinkedList::getTotalBookCount() const {
    return size;
}

void SinglyLinkedList::sortBooksByPageCount() {
    if (head == nullptr || head->next == nullptr) {
        return; // Empty list or single element list is already sorted
    }
    
    std::vector<Book> books;
    BookNode* current = head;
    
    // Extract all books into a vector
    while (current != nullptr) {
        books.push_back(current->data);
        current = current->next;
    }
    
    // Sort the vector by page count in descending order (largest to smallest)
    std::sort(books.begin(), books.end(), 
              [](const Book& a, const Book& b) {
                  return a.getPageCount() > b.getPageCount();
              });
    
    // Rebuild the linked list with sorted books
    current = head;
    for (const auto& book : books) {
        current->data = book;
        current = current->next;
    }
    
    std::cout << "Books sorted by page count (largest to smallest).\n";
    
    // Display the sorted books
    std::cout << "\n+-------+----------------------+----------------------+--------+----------------+------------+-------------+\n";
    std::cout << "| ID    | Title                | Author               | Pages  | Pub Date       | Type       | Language    |\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+------------+-------------+\n";
    
    current = head;
    while (current != nullptr) {
        std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                  << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                  << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                  << std::setw(6) << current->data.getPageCount() << " | "
                  << std::setw(14) << current->data.getPublicationDate() << " | "
                  << std::setw(10) << current->data.getPublisherTypeText() << " | "
                  << std::setw(11) << current->data.getLanguageText() << " |\n";
        current = current->next;
    }
    
    std::cout << "+-------+----------------------+----------------------+--------+----------------+------------+-------------+\n";
}

void SinglyLinkedList::listOldestFiveBooks() const {
    if (head == nullptr) {
        std::cout << "Library is empty.\n";
        return;
    }
    
    std::vector<Book> books;
    BookNode* current = head;
    
    // Extract all books into a vector
    while (current != nullptr) {
        books.push_back(current->data);
        current = current->next;
    }
    
    // Sort the vector by publication date (oldest first)
    // Format is DD-MM-YYYY so we can sort lexicographically by reversing the date parts
    std::sort(books.begin(), books.end(), 
              [](const Book& a, const Book& b) {
                  // Extract dates in format DD-MM-YYYY
                  std::string dateA = a.getPublicationDate();
                  std::string dateB = b.getPublicationDate();
                  
                  // Simple approach: convert to YYYY-MM-DD for proper string comparison
                  if (dateA.length() >= 10 && dateB.length() >= 10) {
                      std::string yearA = dateA.substr(6, 4);
                      std::string monthA = dateA.substr(3, 2);
                      std::string dayA = dateA.substr(0, 2);
                      
                      std::string yearB = dateB.substr(6, 4);
                      std::string monthB = dateB.substr(3, 2);
                      std::string dayB = dateB.substr(0, 2);
                      
                      std::string sortableA = yearA + "-" + monthA + "-" + dayA;
                      std::string sortableB = yearB + "-" + monthB + "-" + dayB;
                      
                      return sortableA < sortableB;
                  }
                  
                  // Fallback to direct string comparison if date formats are invalid
                  return dateA < dateB;
              });
    
    // Display the oldest 5 books (or fewer if there are less than 5)
    std::cout << "\n+-------+----------------------+----------------------+--------+----------------+------------+-------------+\n";
    std::cout << "| ID    | Title                | Author               | Pages  | Pub Date       | Type       | Language    |\n";
    std::cout << "+-------+----------------------+----------------------+--------+----------------+------------+-------------+\n";
    
    int count = 0;
    for (const auto& book : books) {
        if (count >= 5) break;
        
        std::cout << "| " << std::left << std::setw(5) << book.getId() << " | "
                  << std::setw(20) << (book.getTitle().length() > 18 ? book.getTitle().substr(0, 17) + "..." : book.getTitle()) << " | "
                  << std::setw(20) << (book.getAuthor().length() > 18 ? book.getAuthor().substr(0, 17) + "..." : book.getAuthor()) << " | "
                  << std::setw(6) << book.getPageCount() << " | "
                  << std::setw(14) << book.getPublicationDate() << " | "
                  << std::setw(10) << book.getPublisherTypeText() << " | "
                  << std::setw(11) << book.getLanguageText() << " |\n";
        count++;
    }
    
    std::cout << "+-------+----------------------+----------------------+--------+----------------+------------+-------------+\n";
}

void SinglyLinkedList::addDamageNoteToBook(int id, const std::string& damageNote) {
    Book* book = searchBookById(id);
    if (book != nullptr) {
        book->setIsDamaged(true);
        book->setDamageNotes(damageNote);
        std::cout << "Damage note added successfully!\n";
    } else {
        std::cout << "Book with ID " << id << " not found.\n";
    }
}

void SinglyLinkedList::listDamagedBooks() const {
    if (head == nullptr) {
        std::cout << "Library is empty.\n";
        return;
    }
    
    std::cout << "\n+-------+----------------------+----------------------+------------+--------------------------------+\n";
    std::cout << "| ID    | Title                | Author               | Type       | Damage Notes                   |\n";
    std::cout << "+-------+----------------------+----------------------+------------+--------------------------------+\n";
    
    BookNode* current = head;
    bool foundDamaged = false;
    
    while (current != nullptr) {
        if (current->data.getIsDamaged()) {
            std::cout << "| " << std::left << std::setw(5) << current->data.getId() << " | "
                      << std::setw(20) << (current->data.getTitle().length() > 18 ? current->data.getTitle().substr(0, 17) + "..." : current->data.getTitle()) << " | "
                      << std::setw(20) << (current->data.getAuthor().length() > 18 ? current->data.getAuthor().substr(0, 17) + "..." : current->data.getAuthor()) << " | "
                      << std::setw(10) << current->data.getPublisherTypeText() << " | "
                      << std::setw(30) << (current->data.getDamageNotes().length() > 28 ? current->data.getDamageNotes().substr(0, 27) + "..." : current->data.getDamageNotes()) << " |\n";
            foundDamaged = true;
        }
        current = current->next;
    }
    
    std::cout << "+-------+----------------------+----------------------+------------+--------------------------------+\n";
    
    if (!foundDamaged) {
        std::cout << "No damaged books found.\n";
    }
}
