#include <iostream>   // Need this for cin and cout
#include <fstream>    // For reading bookData.txt file
#include <vector>     // To store the books dynamically
#include <string>     // To use strings
#include <sstream>    // For splitting up the text file lines

using namespace std;

// This class creates a blueprint for a Book
class Book {
private: // Keeps these private so they cannot be accessed directly from main
    string title;
    string author;
    int pages;
    string id;
    bool isBorrowed;

public:
    // Constructor to set up the book upon creation
    Book(string t, string a, int p, string i, bool b) {
        title = t;
        author = a;
        pages = p;
        id = i;
        isBorrowed = b;
    }

    // Getters to access the private information
    string getId() { return id; }
    string getTitle() { return title; }
    bool getStatus() { return isBorrowed; }
    
    // Setter to change if the book is borrowed or not
    void setStatus(bool status) { isBorrowed = status; }

    // This prints out all the book's details in a formatted way
    void displayBook() {
        cout << "--------------------------------------\n";
        cout << "Book ID   : " << id << "\n";
        cout << "Title     : " << title << "\n";
        cout << "Author    : " << author << "\n";
        cout << "Pages     : " << pages << "\n";
        
        // Checks if borrowed status is true, print Yes, otherwise print No
        if (isBorrowed) {
            cout << "Status    : Currently Borrowed\n";
        } else {
            cout << "Status    : Available in Library\n";
        }
        cout << "--------------------------------------\n";
    }
};

// Function to print a welcome banner for the user
void printWelcomeBanner() {
    cout << "=========================================\n";
    cout << "      Welcome to the Book Manager!       \n";
    cout << "=========================================\n";
    cout << "Loading library data from file...\n";
}

// Function to load all the books from the text file into the vector
void loadData(vector<Book>& libraryData) {
    ifstream file("bookData.txt"); // Opens the file
    
    if (!file) {
        cout << "Error opening book file! Please check if bookData.txt exists.\n";
        return; // Stops if there is no file
    }

    string line;
    // Goes through the file one line at a time
    while (getline(file, line)) {
        stringstream ss(line); // Turns the line into a stream for splitting
        string t, a, p_str, i, b_str;
        
        // Splits the line by commas and save into string variables
        getline(ss, t, ',');      
        getline(ss, a, ',');      
        getline(ss, p_str, ',');  
        getline(ss, i, ',');      
        getline(ss, b_str, ',');  

        // Fixes the data types
        bool borrowedStatus = (b_str == "true" || b_str == "1");
        
        // Changes the pages string into an actual integer number
        int p = stoi(p_str); 

        // Book object is created from file data and stored in the vector
        libraryData.push_back(Book(t, a, p, i, borrowedStatus));
    }
    file.close(); // Always closes the file when done
    cout << "Data loaded successfully!\n";
}

int main() {
    printWelcomeBanner(); // Shows the intro banner
    
    vector<Book> library; // Creates an empty vector to hold books
    loadData(library);    // Fills the vector using the loadData function
    
    int menuChoice;
    
    // Keesp displaying the menu until the user exits
    while (true) {
        cout << "\nLibrary Menu\n";
        cout << "1. View All Books\n";
        cout << "2. View Single Book\n";
        cout << "3. Borrow a Book\n";
        cout << "4. Return a Book\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        
        cin >> menuChoice;

        // Validation to check if the user typed a letter instead of a number
        if (cin.fail()) {
            cin.clear(); // Clears the error flag
            cin.ignore(1000, '\n'); // Ignores the bad input
            cout << "Invalid input. Please enter a valid number.\n";
            continue; // Skips the rest of the loop and show the menu again
        }

        if (menuChoice == 5) {
            cout << "Exiting the Book Manager. Goodbye!\n";
            break; // Leaves the loop
        }

        // Option 1: Shows everything in the library
        if (menuChoice == 1) {
            cout << "\n--- All Books in Library ---\n";
            // Loops through all the books and print them
            for (int i = 0; i < library.size(); i++) {
                library[i].displayBook();
            }
        } 
        // Option 2: Searches for just one book by its ID
        else if (menuChoice == 2) {
            string searchId;
            cout << "Enter Book ID to search for: ";
            cin >> searchId;
            
            bool found = false;
            for (int i = 0; i < library.size(); i++) {
                if (library[i].getId() == searchId) {
                    library[i].displayBook();
                    found = true;
                    break; // Found it, so stop searching
                }
            }
            if (!found) cout << "Book ID not found in the system.\n";
        } 
        // Option 3 and 4: Borrowing or returning a book
        else if (menuChoice == 3 || menuChoice == 4) {
            string searchId;
            cout << "Enter Book ID: ";
            cin >> searchId;
            
            bool found = false;
            
            for (int i = 0; i < library.size(); i++) {
                if (library[i].getId() == searchId) {
                    
                    // Logic to borrow a book
                    if (menuChoice == 3) {
                        if (!library[i].getStatus()) { // If it is NOT borrowed
                            library[i].setStatus(true); // Checks it out
                            cout << "\nSuccess! You have borrowed '" << library[i].getTitle() << "'.\n";
                        } else {
                            cout << "\nSorry, this book is currently checked out by someone else.\n";
                        }
                    } 
                    // Logic to return a book
                    else if (menuChoice == 4) {
                        if (library[i].getStatus()) { // If it IS borrowed
                            library[i].setStatus(false); // Checks it back in
                            cout << "\nSuccess! You have returned '" << library[i].getTitle() << "'.\n";
                        } else {
                            cout << "\nThis book was not currently borrowed, so it cannot be returned.\n";
                        }
                    }
                    found = true;
                    break; // The book is handled, so break the loop
                }
            }
            if (!found) cout << "Book ID not found in the system.\n";
        } else {
            // Catch any numbers that are not 1 through 5
            cout << "Invalid choice. Please select an option between 1 and 5.\n";
        }
    }
    return 0; // Finished
}
