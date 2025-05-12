# Book Management System

A comprehensive library management system implemented in C++ that uses various data structures to manage book borrowing, returning, reservations, and evaluations.

## Project Overview

The Book Management System provides both user and staff interfaces to manage a library. It implements five interconnected modules using different data structures:

1. **Module 1**: Implemented with Singly Linked List and Doubly Circular Linked List
2. **Module 2**: Implemented with Singly Circular Linked List and Stack
3. **Module 3**: Implemented with Queue
4. **Module 4**: Implemented with Tree
5. **Module 5**: Implemented with Hash Table

## Features

### Staff Interface
- Book Management (Add, Edit, Delete, Search)
- Generate Reports (Borrowed/Returned Books)
- Request Management
- Analytics (Reports by Publication Year, Borrow Duration)
- View Highly Rated Books

### User Interface
- Book Comments & Collection Management
- Borrow & Return Books
- Request Books (Regular and Academic)
- Filter Books (By Publisher, Language, Page Count)
- Rate Books & Get Recommendations

## Data Structures Used

- **Singly Linked List**: For basic book management
- **Doubly Linked List**: For user collections and comments
- **Circular Linked List**: For report generation
- **Stack**: For book borrowing and returning
- **Queue**: For book requests with priority
- **Binary Tree**: For analytics and filtering
- **Hash Table**: For ratings and recommendations

## Building and Running

### Prerequisites
- C++ Compiler (C++17 or later)
- Make

### Compilation
```bash
make
```

### Running
```bash
make run
```

### Cleaning
```bash
make clean
```

## Project Structure

- **include/**: Header files
  - Book.hpp: Book class definition
  - User.hpp: User class definition
  - SinglyLinkedList.hpp: Implementation of singly linked list
  - DoublyLinkedList.hpp: Implementation of doubly linked list
  - CircularLinkedList.hpp: Implementation of circular linked list
  - Stack.hpp: Implementation of stack
  - Queue.hpp: Implementation of queue
  - Tree.hpp: Implementation of binary tree
  - HashTable.hpp: Implementation of hash table
  - Menu.hpp: Menu system

- **src/**: Source files
  - Implementation files for all the above headers
  - main.cpp: Entry point of the application

## Usage

1. Run the application
2. Sign up as a staff or user
3. Log in with your credentials
4. Navigate through the menus to use the system features 