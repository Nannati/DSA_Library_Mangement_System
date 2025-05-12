#pragma once

#include "SinglyLinkedList.hpp"
#include "DoublyLinkedList.hpp"
#include "CircularLinkedList.hpp"
#include "Stack.hpp"
#include "Queue.hpp"
#include "Tree.hpp"
#include "HashTable.hpp"
#include "User.hpp"
#include <vector>

// Global book list declaration
extern SinglyLinkedList bookList;

class Menu {
private:
    DoublyLinkedList userList;
    Stack borrowStack;
    CircularLinkedList reportList;
    Queue requestQueue;
    Tree bookTree;
    HashTable ratingTable;
    std::vector<User> users;
    
public:
    Menu();
    ~Menu();
    
    void showMainMenu();
    void showStaffMenu();
    void showUserMenu();
    
    // Sub-menus
    void bookManagementMenu();
    void commentsAndCollectionMenu();
    void reportsMenu();
    void borrowAndReturnMenu();
    void requestManagementMenu();
    void requestsMenu();
    void analyticsMenu();
    void filtersMenu();
    void ratingsMenu();
    void ratingsAndRecommendationsMenu();
    
    // User management
    void signUp();
    bool login(const std::string& requiredRole);
};
