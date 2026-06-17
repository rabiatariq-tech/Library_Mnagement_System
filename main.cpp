#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

// ---------------- FUNCTION PROTOTYPES ----------------
void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void issueBook();
void returnBook();
void updateBook();
void generateReport();

// ---------------- HELPER FUNCTION ----------------
bool checkBookExists(int searchId) {
    ifstream file("books.txt");

    if (!file) return false;

    int id, quantity;
    char title[50], author[50];

    while (file >> id) {
        file.ignore();
        file.getline(title, 50, '|');
        file.getline(author, 50, '|');
        file >> quantity;
        file.ignore();

        if (id == searchId) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// ---------------- INPUT VALIDATION HELPER ----------------
// Keeps asking until the user enters a valid integer.
// Without this, typing a letter (e.g. "w") leaves cin in a
// fail state and the menu loops forever printing "Invalid choice".
int getValidInt() {
    int value;
    while (!(cin >> value)) {
        cin.clear();             // clear the error flag on cin
        cin.ignore(1000, '\n');  // discard the bad input (e.g. "w")
        cout << "Invalid input! Please enter a number: ";
    }
    return value;
}

// ---------------- CASE-INSENSITIVE COMPARISON HELPER ----------------
// Converts an uppercase letter to lowercase using simple char arithmetic.
char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

// Compares two C-strings ignoring case (e.g. "James" == "JAMES").
bool compareIgnoreCase(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' || b[i] != '\0') {
        if (toLowerChar(a[i]) != toLowerChar(b[i]))
            return false;
        i++;
    }
    return true;
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Delete Book\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Update Book Quantity\n";
        cout << "8. Library Report (Sorted by Quantity)\n";
        cout << "9. Exit\n";

        cout << "Enter your choice: ";
        choice = getValidInt();

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: updateBook(); break;
            case 8: generateReport(); break;
            case 9: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 9);

    return 0;
}

// ---------------- ADD BOOK ----------------
void addBook() {
    int id, quantity;
    char title[50];
    char author[50];

    cout << "\nEnter Book ID: ";
    id = getValidInt();

    if (checkBookExists(id)) {
        cout << "Book with this ID already exists!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Book Title: ";
    cin.getline(title, 50);

    cout << "Enter Author Name: ";
    cin.getline(author, 50);

    cout << "Enter Quantity: ";
    quantity = getValidInt();

    ofstream file("books.txt", ios::app);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    file << id << "|" << title << "|" << author << "|" << quantity << endl;

    file.close();

    cout << "Book added successfully!\n";
}

// ---------------- DISPLAY BOOKS ----------------
void displayBooks() {
    ifstream file("books.txt");

    if (!file) {
        cout << "No records found.\n";
        return;
    }

    int id, quantity;
    char title[50], author[50];

    cout << "\n===== BOOK LIST =====\n";

    while (file >> id) {
        file.ignore();
        file.getline(title, 50, '|');
        file.getline(author, 50, '|');
        file >> quantity;
        file.ignore();

        cout << "ID: " << id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "----------------------\n";
    }

    file.close();
}

// ---------------- SEARCH BOOK ----------------
void searchBook() {
    int choice;
    cout << "\nSearch By:\n1. ID\n2. Title\nEnter choice: ";
    choice = getValidInt();

    ifstream file("books.txt");

    if (!file) {
        cout << "File not found!\n";
        return;
    }

    int id, quantity;
    char title[50], author[50];
    bool found = false;

    if (choice == 1) {
        int searchId;
        cout << "Enter ID: ";
        searchId = getValidInt();

        while (file >> id) {
            file.ignore();
            file.getline(title, 50, '|');
            file.getline(author, 50, '|');
            file >> quantity;
            file.ignore();

            if (id == searchId) {
                cout << "\nBook Found:\n";
                cout << "ID: " << id << "\nTitle: " << title
                     << "\nAuthor: " << author
                     << "\nQuantity: " << quantity << endl;
                found = true;
                break;
            }
        }
    }
    else if (choice == 2) {
        char searchTitle[50];

        cout << "Enter Title: ";
        cin.ignore();
        cin.getline(searchTitle, 50);

        while (file >> id) {
            file.ignore();
            file.getline(title, 50, '|');
            file.getline(author, 50, '|');
            file >> quantity;
            file.ignore();

            // Case-insensitive match: "C++ Basics" == "c++ basics"
            if (compareIgnoreCase(title, searchTitle)) {
                cout << "\nBook Found:\n";
                cout << "ID: " << id << "\nTitle: " << title
                     << "\nAuthor: " << author
                     << "\nQuantity: " << quantity << endl;
                found = true;
            }
        }
    }
    else {
        cout << "Invalid search option!\n";
    }

    if (!found && (choice == 1 || choice == 2))
        cout << "Book not found!\n";

    file.close();
}

// ---------------- UPDATE BOOK QUANTITY ----------------
void updateBook() {
    char searchTitle[50], searchAuthor[50];
    int addQty;

    cout << "\nEnter Book Title: ";
    cin.ignore();
    cin.getline(searchTitle, 50);

    cout << "Enter Author Name: ";
    cin.getline(searchAuthor, 50);

    cout << "Enter quantity to add: ";
    addQty = getValidInt();

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "File error!\n";
        return;
    }

    int id, quantity;
    char title[50], author[50];
    bool found = false;

    while (file >> id) {
        file.ignore();
        file.getline(title, 50, '|');
        file.getline(author, 50, '|');
        file >> quantity;
        file.ignore();

        // Case-insensitive match on both title and author
        bool titleMatch = compareIgnoreCase(title, searchTitle);
        bool authorMatch = compareIgnoreCase(author, searchAuthor);

        if (titleMatch && authorMatch) {
            quantity += addQty;
            found = true;
        }

        temp << id << "|" << title << "|" << author << "|" << quantity << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        cout << "Book quantity updated successfully!\n";
    else
        cout << "Book not found!\n";
}

// ---------------- DELETE BOOK ----------------
void deleteBook() {
    int searchId;
    cout << "\nEnter Book ID to delete: ";
    searchId = getValidInt();

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "File error!\n";
        return;
    }

    int id, quantity;
    char title[50], author[50];
    bool found = false;

    while (file >> id) {
        file.ignore();
        file.getline(title, 50, '|');
        file.getline(author, 50, '|');
        file >> quantity;
        file.ignore();

        if (id == searchId) {
            found = true;
            continue; // skip writing this record -> effectively deletes it
        }

        temp << id << "|" << title << "|" << author << "|" << quantity << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        cout << "Book deleted successfully!\n";
    else
        cout << "Book not found!\n";
}

// ---------------- ISSUE BOOK ----------------
void issueBook() {
    int searchId;
    cout << "\nEnter Book ID to issue: ";
    searchId = getValidInt();

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "File error!\n";
        return;
    }

    int id, quantity;
    char title[50], author[50];
    bool found = false, available = false;

    while (file >> id) {
        file.ignore();
        file.getline(title, 50, '|');
        file.getline(author, 50, '|');
        file >> quantity;
        file.ignore();

        if (id == searchId) {
            found = true;
            if (quantity > 0) {
                available = true;
                quantity--;
            }
        }

        temp << id << "|" << title << "|" << author << "|" << quantity << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found) {
        cout << "Book not found!\n";
        return;
    }

    if (!available) {
        cout << "No copies available to issue!\n";
        return;
    }

    char borrower[50];
    cout << "Enter Borrower Name: ";
    cin.ignore();
    cin.getline(borrower, 50);

    ofstream issueFile("issued.txt", ios::app);
    issueFile << searchId << "|" << borrower << endl;
    issueFile.close();

    cout << "Book issued successfully to " << borrower << "!\n";
}

// ---------------- RETURN BOOK ----------------
void returnBook() {
    int searchId;
    char borrower[50];

    cout << "\nEnter Book ID to return: ";
    searchId = getValidInt();

    cout << "Enter Borrower Name: ";
    cin.ignore();
    cin.getline(borrower, 50);

    // Step 1: remove the matching record from issued.txt
    ifstream issueFile("issued.txt");
    ofstream tempIssue("tempIssue.txt");

    if (!issueFile || !tempIssue) {
        cout << "No issued records found!\n";
        return;
    }

    int id;
    char name[50];
    bool found = false;

    while (issueFile >> id) {
        issueFile.ignore();
        issueFile.getline(name, 50);

        bool idMatch = (id == searchId);
        // Case-insensitive match: "Ali Khan" == "ali khan"
        bool nameMatch = compareIgnoreCase(name, borrower);

        if (idMatch && nameMatch && !found) {
            found = true;
            continue; // remove this record
        }

        tempIssue << id << "|" << name << endl;
    }

    issueFile.close();
    tempIssue.close();

    remove("issued.txt");
    rename("tempIssue.txt", "issued.txt");

    if (!found) {
        cout << "No matching issue record found!\n";
        return;
    }

    // Step 2: increment quantity back in books.txt
    ifstream file("books.txt");
    ofstream temp("temp.txt");

    if (!file || !temp) {
        cout << "File error!\n";
        return;
    }

    int bookId, quantity;
    char title[50], author[50];

    while (file >> bookId) {
        file.ignore();
        file.getline(title, 50, '|');
        file.getline(author, 50, '|');
        file >> quantity;
        file.ignore();

        if (bookId == searchId) {
            quantity++;
        }

        temp << bookId << "|" << title << "|" << author << "|" << quantity << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    cout << "Book returned successfully!\n";
}

// ---------------- LIBRARY REPORT (Dynamic Memory + Double Pointers) ----------------
void generateReport() {
    ifstream file("books.txt");

    if (!file) {
        cout << "No records found.\n";
        return;
    }

    // ---- First pass: count how many records exist ----
    int count = 0;
    int tId, tQty;
    char tTitle[50], tAuthor[50];

    while (file >> tId) {
        file.ignore();
        file.getline(tTitle, 50, '|');
        file.getline(tAuthor, 50, '|');
        file >> tQty;
        file.ignore();
        count++;
    }
    file.close();

    if (count == 0) {
        cout << "No records found.\n";
        return;
    }

    // ---- Dynamic memory allocation ----
    int *ids = new int[count];
    int *quantities = new int[count];
    char **titles = new char*[count];   // array of pointers (double pointer)
    char **authors = new char*[count];

    for (int i = 0; i < count; i++) {
        titles[i] = new char[50];
        authors[i] = new char[50];
    }

    // ---- Second pass: load data into dynamic arrays ----
    ifstream file2("books.txt");
    int index = 0;

    while (file2 >> ids[index]) {
        file2.ignore();
        file2.getline(titles[index], 50, '|');
        file2.getline(authors[index], 50, '|');
        file2 >> quantities[index];
        file2.ignore();
        index++;
    }
    file2.close();

    // ---- Bubble sort by quantity (ascending), using pointer arithmetic ----
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (*(quantities + j) > *(quantities + j + 1)) {
                int tempQ = quantities[j];
                quantities[j] = quantities[j + 1];
                quantities[j + 1] = tempQ;

                int tempI = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = tempI;

                // swap pointers, not the actual char arrays
                char *tempT = titles[j];
                titles[j] = titles[j + 1];
                titles[j + 1] = tempT;

                char *tempA = authors[j];
                authors[j] = authors[j + 1];
                authors[j + 1] = tempA;
            }
        }
    }

    // ---- Display report ----
    cout << "\n===== LIBRARY REPORT (Sorted by Quantity, Low to High) =====\n";
    for (int i = 0; i < count; i++) {
        cout << "ID: " << ids[i]
             << " | Title: " << titles[i]
             << " | Author: " << authors[i]
             << " | Quantity: " << quantities[i] << endl;

        if (quantities[i] == 0)
            cout << "   >> OUT OF STOCK!\n";
        else if (quantities[i] <= 2)
            cout << "   >> LOW STOCK WARNING!\n";
    }

    // ---- Free dynamic memory (avoid memory leaks) ----
    for (int i = 0; i < count; i++) {
        delete[] titles[i];
        delete[] authors[i];
    }
    delete[] titles;
    delete[] authors;
    delete[] ids;
    delete[] quantities;
}