#include "Inventory.h"
#include <iostream>

// Constructor
Inventory::Inventory() {
    head = nullptr;
}

// Destructor
Inventory::~Inventory() {
    Node* current = head;

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;

        delete temp->data;
        delete temp;
    }

    head = nullptr;
}

// Add a book (sorted by title)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    Node* newNode = new Node;
    newNode->data = bookPtr;
    newNode->next = nullptr;

    if (head == nullptr || bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head;
        head = newNode;
    } else {
        Node* current = head;

        while (current->next != nullptr &&
               current->next->data->getTitle() < bookPtr->getTitle()) {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;
    }

    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books
void Inventory::displayAll() const {
    if (head == nullptr) {
        std::cout << "No books in inventory.\n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";

    Node* current = head;
    int count = 0;

    while (current != nullptr) {
        count++;
        std::cout << "Book #" << count << ":\n";
        current->data->displayInfo();
        current = current->next;
    }

    std::cout << "Total books: " << count << "\n\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    if (head == nullptr) {
        std::cout << "Book '" << title << "' not found in inventory.\n";
        return;
    }

    if (head->data->getTitle() == title) {
        Node* temp = head;
        head = head->next;

        delete temp->data;
        delete temp;

        std::cout << "Removing book: " << title << "\n";
        return;
    }

    Node* current = head;

    while (current->next != nullptr &&
           current->next->data->getTitle() != title) {
        current = current->next;
    }

    if (current->next != nullptr) {
        Node* temp = current->next;
        current->next = temp->next;

        delete temp->data;
        delete temp;

        std::cout << "Removing book: " << title << "\n";
    } else {
        std::cout << "Book '" << title << "' not found in inventory.\n";
    }
}

// Get number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    Node* current = head;

    while (current != nullptr) {
        count++;
        current = current->next;
    }

    return count;
}

// Find a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data->getTitle() == title) {
            return current->data;
        }
        current = current->next;
    }

    return nullptr;
}

// Check if empty
bool Inventory::isEmpty() const {
    return head == nullptr;
}