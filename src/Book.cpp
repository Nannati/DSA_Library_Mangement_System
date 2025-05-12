#include "../include/Book.hpp"
#include <sstream>
#include <iomanip>

Book::Book() : id(0), title(""), author(""), pageCount(0),
               publicationDate(""), isDamaged(false), damageNotes(""), 
               publisherType(0), language(0), category(""), isAvailable(true), 
               addedDate(time(nullptr)), borrowDate(0), returnDate(0), borrowerId(""), 
               rating(0) {}

Book::Book(int id, const std::string& title, const std::string& author, int pageCount, 
           const std::string& publicationDate, int publisherType, int language, 
           const std::string& category)
    : id(id), title(title), author(author), pageCount(pageCount), 
      publicationDate(publicationDate), isDamaged(false), 
      damageNotes(""), publisherType(publisherType), 
      language(language), category(category), isAvailable(true), 
      addedDate(time(nullptr)), borrowDate(0), returnDate(0), borrowerId(""), rating(0) {}

// Getters
int Book::getId() const { return id; }
std::string Book::getTitle() const { return title; }
std::string Book::getAuthor() const { return author; }
int Book::getPageCount() const { return pageCount; }
std::string Book::getPublicationDate() const { return publicationDate; }
bool Book::getIsDamaged() const { return isDamaged; }
std::string Book::getDamageNotes() const { return damageNotes; }
int Book::getPublisherType() const { return publisherType; }
int Book::getLanguage() const { return language; }
std::string Book::getCategory() const { return category; }
bool Book::getIsAvailable() const { return isAvailable; }
time_t Book::getAddedDate() const { return addedDate; }
time_t Book::getBorrowDate() const { return borrowDate; }
time_t Book::getReturnDate() const { return returnDate; }
std::string Book::getBorrowerId() const { return borrowerId; }
int Book::getRating() const { return rating; }

// Setters
void Book::setId(int id) { this->id = id; }
void Book::setTitle(const std::string& title) { this->title = title; }
void Book::setAuthor(const std::string& author) { this->author = author; }
void Book::setPageCount(int pageCount) { this->pageCount = pageCount; }
void Book::setPublicationDate(const std::string& publicationDate) { this->publicationDate = publicationDate; }
void Book::setIsDamaged(bool isDamaged) { this->isDamaged = isDamaged; }
void Book::setDamageNotes(const std::string& damageNotes) { this->damageNotes = damageNotes; }
void Book::setPublisherType(int publisherType) { 
    // Enforce only valid publisher types (0: Local, 1: Foreign)
    this->publisherType = (publisherType == 0 || publisherType == 1) ? publisherType : 0; 
}
void Book::setLanguage(int language) { this->language = language; }
void Book::setCategory(const std::string& category) { this->category = category; }
void Book::setIsAvailable(bool isAvailable) { this->isAvailable = isAvailable; }
void Book::setAddedDate(time_t addedDate) { this->addedDate = addedDate; }
void Book::setBorrowDate(time_t borrowDate) { this->borrowDate = borrowDate; }
void Book::setReturnDate(time_t returnDate) { this->returnDate = returnDate; }
void Book::setBorrowerId(const std::string& borrowerId) { this->borrowerId = borrowerId; }
void Book::setRating(int rating) { this->rating = (rating >= 1 && rating <= 5) ? rating : 0; }

// Helper methods to get textual representations
std::string Book::getPublisherTypeText() const {
    switch(publisherType) {
        case 0: return "Local";
        case 1: return "Foreign";
        default: return "Unknown";
    }
}

std::string Book::getLanguageText() const {
    switch(language) {
        case 0: return "Turkish";
        case 1: return "English";
        default: return "Unknown";
    }
}

// Methods for borrowing, returning, etc.
void Book::borrow(const std::string& borrowerId) {
    if (isAvailable) {
        this->borrowerId = borrowerId;
        this->borrowDate = time(nullptr);
        this->isAvailable = false;
    }
}

void Book::returnBook() {
    if (!isAvailable) {
        this->returnDate = time(nullptr);
        this->isAvailable = true;
    }
}

void Book::addDamageNote(const std::string& note) {
    this->isDamaged = true;
    this->damageNotes = note;
}

std::string Book::getFormattedAddedDate() const {
    if (addedDate == 0) return "N/A";
    
    std::tm* timeinfo = std::localtime(&addedDate);
    std::ostringstream oss;
    oss << std::put_time(timeinfo, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string Book::getFormattedBorrowDate() const {
    if (borrowDate == 0) return "N/A";
    
    std::tm* timeinfo = std::localtime(&borrowDate);
    std::ostringstream oss;
    oss << std::put_time(timeinfo, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string Book::getFormattedReturnDate() const {
    if (returnDate == 0) return "N/A";
    
    std::tm* timeinfo = std::localtime(&returnDate);
    std::ostringstream oss;
    oss << std::put_time(timeinfo, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}
