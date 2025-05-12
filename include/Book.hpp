#pragma once

#include <string>
#include <ctime>

class Book {
private:
    int id;                 // Unique identifier
    std::string title;      // Book title
    std::string author;     // Author name
    int pageCount;          // Number of pages
    std::string publicationDate; // Full publication date (DD-MM-YYYY)
    bool isDamaged;         // Damage status
    std::string damageNotes; // Notes about damage
    int publisherType;      // 0: local, 1: domestic, 2: foreign
    int language;           // 0: Turkish, 1: English
    std::string category;   // Book category/genre
    bool isAvailable;       // Available for borrowing
    time_t addedDate;       // Date added to library
    
    // For borrowed books
    time_t borrowDate;      // When the book was borrowed
    time_t returnDate;      // When the book was returned
    std::string borrowerId; // ID of user who borrowed
    int rating;             // Rating (1-5) if rated

public:
    // Constructors
    Book();
    Book(int id, const std::string& title, const std::string& author, int pageCount, 
         const std::string& publicationDate, int publisherType, int language, 
         const std::string& category);
    
    // Getters
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getPageCount() const;
    std::string getPublicationDate() const;
    bool getIsDamaged() const;
    std::string getDamageNotes() const;
    int getPublisherType() const;
    int getLanguage() const;
    std::string getCategory() const;
    bool getIsAvailable() const;
    time_t getAddedDate() const;
    time_t getBorrowDate() const;
    time_t getReturnDate() const;
    std::string getBorrowerId() const;
    int getRating() const;
    
    // Setters
    void setId(int id);
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setPageCount(int pageCount);
    void setPublicationDate(const std::string& publicationDate);
    void setIsDamaged(bool isDamaged);
    void setDamageNotes(const std::string& damageNotes);
    void setPublisherType(int publisherType);
    void setLanguage(int language);
    void setCategory(const std::string& category);
    void setIsAvailable(bool isAvailable);
    void setAddedDate(time_t addedDate);
    void setBorrowDate(time_t borrowDate);
    void setReturnDate(time_t returnDate);
    void setBorrowerId(const std::string& borrowerId);
    void setRating(int rating);
    
    // Methods for borrowing, returning, etc.
    void borrow(const std::string& borrowerId);
    void returnBook();
    void addDamageNote(const std::string& note);
    std::string getFormattedAddedDate() const;
    std::string getFormattedBorrowDate() const;
    std::string getFormattedReturnDate() const;
    
    // Helper methods to get textual representations
    std::string getPublisherTypeText() const;
    std::string getLanguageText() const;
};
