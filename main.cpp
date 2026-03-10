/*
Author: Mahaila Guzman
Date: 3/10/26
Purpose: using pointers to make an inventory store that can add a new book, display books and remove a book
*/


#include <iostream>
#include <vector>
#include <string>

using namespace std;

// holds data for a single book
class Book {
private:
    string title;
    string author;
    double price;

public:
    // constructor
    Book(string t, string a, double p) : title(t), author(a), price(p) {}

    // prints the details of the book
    void displayInfo() const {
        cout << "Title: " << title << " | Author: " << author << " | Price: $" << price << endl;
    }
};

// has the pointers and is used to delete them
class Inventory {
private:
    vector<Book*> books; // pointer that stores memory

public:
    // destructor for end of program
    ~Inventory() {
        cout << "\n[System] RAII Alert: Inventory object is being destroyed." << endl;
        cout << "[System] Deallocating memory for " << books.size() << " book(s)..." << endl;

        for (Book* b : books) {
            delete b; // frees up memory for each book
        }
        books.clear();
        cout << "[System] Memory is now clean. Goodbye!" << endl;
    }

    void addBook(Book* bookPtr) {
        books.push_back(bookPtr);
    }

    void displayAll() const {
        if (books.empty()) {
            cout << "\nInventory is currently empty." << endl;
            return;
        }
        cout << "\n--- Current Inventory ---" << endl;
        for (int i = 0; i < books.size(); i++) {
            cout << i << ". ";
            // use -> because for the pointer
            books[i]->displayInfo();
        }
    }

    void removeBook(int index) {
        if (index >= 0 && index < books.size()) {
            // deletes memory before deleting pointer from the vector
            delete books[index];
            books.erase(books.begin() + index);
            cout << "Book at index " << index << " has been deleted and removed." << endl;
        } else {
            cout << "Error: Invalid index." << endl;
        }
    }
};

int main() {
    // 'store' is created, when the code ends, it will be destroyed
    Inventory store;
    int userChoice = 0;

    while (userChoice != 4) {
        cout << "\n--- Book Inventory Management ---" << endl;
        cout << "1. Add New Book (Dynamic Allocation)" << endl;
        cout << "2. Display All Books" << endl;
        cout << "3. Remove Book (Manual Delete)" << endl;
        cout << "4. Quit Program" << endl;
        cout << "Selection: ";
        cin >> userChoice;

        if (userChoice == 1) {
            string t, a;
            double p;

            cout << "Enter Title: ";
            cin.ignore(); // gets rid of buffer so 'getline' fucntions properly
            getline(cin, t);

            cout << "Enter Author: ";
            getline(cin, a);

            cout << "Enter Price: ";
            cin >> p;

            // creates the book and returns pointer
            Book* newBookPtr = new Book(t, a, p);
            store.addBook(newBookPtr);
            cout << "Book added to inventory." << endl;

        } else if (userChoice == 2) {
            store.displayAll();

        } else if (userChoice == 3) {
            int idx;
            store.displayAll();
            if (userChoice != 2) { // double checks that there is something to be deleted
                cout << "Enter the index number to remove: ";
                cin >> idx;
                store.removeBook(idx);
            }

        } else if (userChoice == 4) {
            cout << "Closing inventory..." << endl;
        } else {
            cout << "Invalid selection. Try again." << endl;
        }
    }

    return 0;
    // destructor for 'store' runs
}