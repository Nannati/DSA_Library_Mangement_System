#pragma once

#include "SinglyLinkedList.hpp"
#include "DoublyLinkedList.hpp"
#include "CircularLinkedList.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "Tree.hpp"
#include "HashTable.hpp"
#include "User.hpp"
#include <vector>

// Global book list declaration
extern SinglyLinkedList bookList;

class Menu {
private:
    std::vector<User> users;
    // Data structures as class members
    DoublyLinkedList userList;
    CircularLinkedList reportList;
    Queue requestQueue;
    Stack borrowStack;
    Tree bookTree;
    HashTable ratingTable;
    
    bool login(const std::string& requiredRole);
    void signUp();
    
    // Menu modules
    void showStaffMenu();
    void showUserMenu();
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
    
    // Method to initialize mock data
    void initializeMockData();
    
public:
    Menu();
    ~Menu();
    void showMainMenu();
};
