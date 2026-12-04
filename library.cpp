#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <fstream>

using namespace std;

// =====================================
// 1. BOOK CLASS
// =====================================

class Book {
public:
    enum Genre {
        fiction = 1,
        nonfiction,
        periodical,
        biography,
        children
    };

private:
    string ISBN;
    string Title;
    string Author;
    int copyright_date;
    bool checked_out;
    string borrowedBy;
    Genre genre;

public:
    Book(string i, string t, string a, int d, Genre g)
        : ISBN(i), Title(t), Author(a),
          copyright_date(d), checked_out(false),
          borrowedBy(""), genre(g) {}

    string getISBN() const {
        return ISBN;
    }

    string getTitle() const {
        return Title;
    }

    string getAuthor() const {
        return Author;
    }

    bool isCheckedOut() const {
        return checked_out;
    }

    string getBorrowedBy() const {
        return borrowedBy;
    }

    bool operator==(const Book& other) const {
        return ISBN == other.ISBN;
    }

    void checkOut(string card) {
        checked_out = true;
        borrowedBy = card;
    }

    void checkIn() {
        checked_out = false;
        borrowedBy = "";
    }

    string displayGenre() const {
        switch (genre) {
            case fiction: return "Fiction";
            case nonfiction: return "Nonfiction";
            case periodical: return "Periodical";
            case biography: return "Biography";
            case children: return "Children";
            default: return "Unknown";
        }
    }

    friend ostream& operator<<(ostream& out, const Book& b) {
        out << "Title: " << b.Title << endl;
        out << "Author: " << b.Author << endl;
        out << "ISBN: " << b.ISBN << endl;
        out << "Copyright year: " << b.copyright_date << endl;
        out << "Genre: " << b.displayGenre() << endl;

        return out;
    }
};

// =====================================
// 2. PATRON CLASS
// =====================================

class Patron {
private:
    string username;
    string card_number;
    int owed_fees;

public:
    Patron(string u, string c, int f)
        : username(u), card_number(c), owed_fees(f) {}

    string getUsername() const {
        return username;
    }

    string getCardNumber() const {
        return card_number;
    }

    int getOwedFees() const {
        return owed_fees;
    }

    bool owesFees() const {
        return owed_fees > 0;
    }
};

// =====================================
// 3. TRANSACTION CLASS
// =====================================

class Transaction {
private:
    Book book;
    Patron patron;
    string activity;
    string date;

public:
    Transaction(Book b, Patron p, string a, string d)
        : book(b), patron(p), activity(a), date(d) {}

    void display() const {
        cout << "\nTransaction Details" << endl;
        cout << book;
        cout << "Patron: " << patron.getUsername() << endl;
        cout << "Card number: " << patron.getCardNumber() << endl;
        cout << "Activity: " << activity << endl;
        cout << "Date: " << date << endl;
    }
};

// =====================================
// 4. LIBRARY CLASS
// =====================================

class Library {
private:
    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    int findBook(string isbn) const {
        for (int i = 0; i < books.size(); i++) {
            if (books[i].getISBN() == isbn)
                return i;
        }
        return -1;
    }

    int findPatron(string card) const {
        for (int i = 0; i < patrons.size(); i++) {
            if (patrons[i].getCardNumber() == card)
                return i;
        }
        return -1;
    }

public:

    // ADD A BOOK
    void addBook(Book b) {
        if (findBook(b.getISBN()) != -1) {
            cout << "Book already exists." << endl;
            return;
        }

        books.push_back(b);
        cout << "Book added successfully." << endl;
    }

    // REGISTER A PATRON
    void addPatron(Patron p) {
        if (findPatron(p.getCardNumber()) != -1) {
            cout << "Patron already exists." << endl;
            return;
        }

        patrons.push_back(p);
        cout << "Patron registered successfully." << endl;
    }

    // BORROW A BOOK
    void checkOutBook(string isbn, string card, string date) {
        int bookIndex = findBook(isbn);
        int patronIndex = findPatron(card);

        if (bookIndex == -1) {
            cout << "Book not found." << endl;
            return;
        }

        if (patronIndex == -1) {
            cout << "Patron not found." << endl;
            return;
        }

        if (patrons[patronIndex].owesFees()) {
            cout << "Patron owes library fees." << endl;
            return;
        }

        if (books[bookIndex].isCheckedOut()) {
            cout << "Book is already borrowed." << endl;
            return;
        }

        books[bookIndex].checkOut(card);

        Transaction t(books[bookIndex],
                      patrons[patronIndex],
                      "Borrowed", date);

        transactions.push_back(t);

        cout << "Book borrowed successfully!" << endl;
    }

    // RETURN A BOOK
    void checkInBook(string isbn, string card, string date) {
        int bookIndex = findBook(isbn);
        int patronIndex = findPatron(card);

        if (bookIndex == -1 || patronIndex == -1) {
            cout << "Book or patron not found." << endl;
            return;
        }

        if (!books[bookIndex].isCheckedOut()) {
            cout << "Book is not borrowed." << endl;
            return;
        }

        if (books[bookIndex].getBorrowedBy() != card) {
            cout << "This book was borrowed by another patron." << endl;
            return;
        }

        Transaction t(books[bookIndex],
                      patrons[patronIndex],
                      "Returned", date);

        transactions.push_back(t);

        books[bookIndex].checkIn();

        cout << "Book returned successfully!" << endl;
    }

    // DISPLAY BOOKS
    void displayBooks(bool availableOnly = false) const {
        bool found = false;

        cout << "\nLIBRARY BOOKS" << endl;

        for (int i = 0; i < books.size(); i++) {

            if (availableOnly && books[i].isCheckedOut())
                continue;

            found = true;

            cout << "\n" << books[i];

            if (books[i].isCheckedOut()) {
                cout << "Status: Borrowed" << endl;
                cout << "Borrower's card: "
                     << books[i].getBorrowedBy() << endl;
            } else {
                cout << "Status: Available" << endl;
            }
        }

        if (!found)
            cout << "No books found." << endl;
    }

    // DISPLAY PATRONS
    void displayPatrons() const {
        cout << "\nREGISTERED PATRONS" << endl;

        for (int i = 0; i < patrons.size(); i++) {
            cout << "Name: " << patrons[i].getUsername()
                 << " | Card: " << patrons[i].getCardNumber()
                 << " | Fees: " << patrons[i].getOwedFees()
                 << endl;
        }
    }

    // DISPLAY PATRONS WITH FEES
    void displayPatronsWithFees() const {
        bool found = false;

        cout << "\nPATRONS WHO OWE FEES" << endl;

        for (int i = 0; i < patrons.size(); i++) {
            if (patrons[i].owesFees()) {
                cout << patrons[i].getUsername()
                     << " - Fees: "
                     << patrons[i].getOwedFees() << endl;
                found = true;
            }
        }

        if (!found)
            cout << "No patrons owe fees." << endl;
    }

    // DISPLAY TRANSACTIONS
    void displayTransactions() const {
        if (transactions.empty()) {
            cout << "No transactions recorded." << endl;
            return;
        }

        for (int i = 0; i < transactions.size(); i++) {
            transactions[i].display();
        }
    }
};

// =====================================
// 5. INPUT FUNCTIONS
// =====================================

int readInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a number." << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(string message) {
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

Book::Genre readGenre() {
    cout << "\nBOOK GENRES" << endl;
    cout << "1. Fiction" << endl;
    cout << "2. Nonfiction" << endl;
    cout << "3. Periodical" << endl;
    cout << "4. Biography" << endl;
    cout << "5. Children" << endl;

    int choice;

    do {
        choice = readInt("Choose genre: ");

        if (choice < 1 || choice > 5)
            cout << "Choose between 1 and 5." << endl;

    } while (choice < 1 || choice > 5);

    return static_cast<Book::Genre>(choice);
}

// =====================================
// 6. LIBRARIAN REGISTRATION AND LOGIN
// =====================================

bool setupLibrarianAccount() {

    ifstream checkFile("librarians.txt");

    if (checkFile.good()) {
        checkFile.close();
        return true;
    }

    checkFile.close();

    cout << "\n====================================" << endl;
    cout << "     FIRST-TIME LIBRARIAN SETUP" << endl;
    cout << "====================================" << endl;

    cout << "No librarian account was found." << endl;
    cout << "Register the first librarian account." << endl;

    string username, password;

    do {
        cout << "Create librarian username: ";
        getline(cin, username);

        if (username.empty())
            cout << "Username cannot be empty." << endl;

    } while (username.empty());

    do {
        cout << "Create librarian password: ";
        getline(cin, password);

        if (password.empty())
            cout << "Password cannot be empty." << endl;

    } while (password.empty());

    ofstream saveFile("librarians.txt");

    if (!saveFile) {
        cout << "Error saving librarian account." << endl;
        return false;
    }

    saveFile << username << endl;
    saveFile << password << endl;

    saveFile.close();

    cout << "\nLibrarian registered successfully!" << endl;

    return true;
}

// LIBRARIAN LOGIN
bool librarianLogin() {

    ifstream accountFile("librarians.txt");

    if (!accountFile) {
        cout << "Cannot open librarian account file." << endl;
        return false;
    }

    string savedUsername, savedPassword;

    getline(accountFile, savedUsername);
    getline(accountFile, savedPassword);

    accountFile.close();

    if (savedUsername.empty() || savedPassword.empty()) {
        cout << "Librarian account file is invalid." << endl;
        return false;
    }

    cout << "\n====================================" << endl;
    cout << "          LIBRARIAN LOGIN" << endl;
    cout << "====================================" << endl;

    const int maximumAttempts = 3;

    for (int attempt = 1; attempt <= maximumAttempts; attempt++) {

        string username, password;

        cout << "\nUsername: ";
        getline(cin, username);

        cout << "Password: ";
        getline(cin, password);

        if (username == savedUsername &&
            password == savedPassword) {

            cout << "\nLogin successful. Welcome, "
                 << savedUsername << "!" << endl;

            return true;
        }

        cout << "Incorrect username or password." << endl;

        cout << "Attempts remaining: "
             << maximumAttempts - attempt << endl;
    }

    cout << "\nAccess denied!" << endl;

    return false;
}

// =====================================
// 7. MAIN FUNCTION
// =====================================

int main() {

    // FIRST-TIME LIBRARIAN REGISTRATION
    if (!setupLibrarianAccount()) {
        return 1;
    }

    // REQUIRE LIBRARIAN LOGIN
    if (!librarianLogin()) {
        return 0;
    }

    Library library;
    int choice;

    // SAMPLE BOOKS
    library.addBook(Book("101", "Things Fall Apart",
                         "Chinua Achebe", 1958, Book::fiction));

    library.addBook(Book("102", "Introduction to C++",
                         "Bjarne Stroustrup", 2013, Book::nonfiction));

    library.addBook(Book("103", "National Geographic",
                         "Various Authors", 2024, Book::periodical));

    // SAMPLE PATRONS
    library.addPatron(Patron("Alice", "001", 0));
    library.addPatron(Patron("Bob", "002", 100));
    library.addPatron(Patron("Charlie", "003", 0));

    do {

        cout << "\n====================================" << endl;
        cout << "       LIBRARY MANAGEMENT SYSTEM" << endl;
        cout << "====================================" << endl;

        cout << "1. Add a new book" << endl;
        cout << "2. Register a new patron" << endl;
        cout << "3. Borrow a book" << endl;
        cout << "4. Return a book" << endl;
        cout << "5. Display all books" << endl;
        cout << "6. Display available books" << endl;
        cout << "7. Display registered patrons" << endl;
        cout << "8. Display patrons who owe fees" << endl;
        cout << "9. Display transactions" << endl;
        cout << "0. Exit" << endl;

        choice = readInt("\nEnter your choice: ");

        switch (choice) {

            case 1: {
                string isbn = readText("Enter ISBN: ");
                string title = readText("Enter title: ");
                string author = readText("Enter author: ");
                int year = readInt("Enter copyright year: ");
                Book::Genre genre = readGenre();

                library.addBook(Book(isbn, title, author, year, genre));
                break;
            }

            case 2: {
                string name = readText("Enter patron name: ");
                string card = readText("Enter card number: ");
                int fees = readInt("Enter outstanding fees: ");

                if (fees < 0) {
                    cout << "Fees cannot be negative." << endl;
                } else {
                    library.addPatron(Patron(name, card, fees));
                }
                break;
            }

            case 3: {
                string isbn = readText("Enter book ISBN: ");
                string card = readText("Enter patron card number: ");
                string date = readText("Enter borrowing date: ");

                library.checkOutBook(isbn, card, date);
                break;
            }

            case 4: {
                string isbn = readText("Enter book ISBN: ");
                string card = readText("Enter patron card number: ");
                string date = readText("Enter return date: ");

                library.checkInBook(isbn, card, date);
                break;
            }

            case 5:
                library.displayBooks();
                break;

            case 6:
                library.displayBooks(true);
                break;

            case 7:
                library.displayPatrons();
                break;

            case 8:
                library.displayPatronsWithFees();
                break;

            case 9:
                library.displayTransactions();
                break;

            case 0:
                cout << "Thank you for using the system!" << endl;
                break;

            default:
                cout << "Invalid choice. Try again." << endl;
        }

    } while (choice != 0);

    return 0;
}
