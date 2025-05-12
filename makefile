#Run the program with mingw32-make
RUN-COMMAND = mingw32-make

# Compiler and flags
CXX = g++
CXXFLAGS = -I ./include/

# Directories
LIB_DIR = lib
BIN_DIR = bin

# Create directories manually first
all: create_dirs compile combine run

create_dirs:
	@if not exist $(LIB_DIR) mkdir $(LIB_DIR)
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

# Source files
SRC_FILES = Book CircularLinkedList DoublyLinkedList HashTable Menu Queue SinglyLinkedList Stack Tree User

compile:
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/Book.o -c ./src/Book.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/CircularLinkedList.o -c ./src/CircularLinkedList.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/DoublyLinkedList.o -c ./src/DoublyLinkedList.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/HashTable.o -c ./src/HashTable.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/Menu.o -c ./src/Menu.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/Queue.o -c ./src/Queue.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/SinglyLinkedList.o -c ./src/SinglyLinkedList.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/Stack.o -c ./src/Stack.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/Tree.o -c ./src/Tree.cpp
	$(CXX) $(CXXFLAGS) -o $(LIB_DIR)/User.o -c ./src/User.cpp

combine:
	$(CXX) $(CXXFLAGS) -o $(BIN_DIR)/BookManagementSystem \
	$(LIB_DIR)/Book.o \
	$(LIB_DIR)/CircularLinkedList.o \
	$(LIB_DIR)/DoublyLinkedList.o \
	$(LIB_DIR)/HashTable.o \
	$(LIB_DIR)/Menu.o \
	$(LIB_DIR)/Queue.o \
	$(LIB_DIR)/SinglyLinkedList.o \
	$(LIB_DIR)/Stack.o \
	$(LIB_DIR)/Tree.o \
	$(LIB_DIR)/User.o \
	./src/main.cpp

run:
	$(BIN_DIR)/BookManagementSystem

# Build only (compile + combine) without running
build: create_dirs compile combine

# Clean generated files
clean:
	@if exist $(LIB_DIR) del /Q /F $(LIB_DIR)\*
	@if exist $(BIN_DIR) del /Q /F $(BIN_DIR)\*

.PHONY: create_dirs compile combine run all clean build
