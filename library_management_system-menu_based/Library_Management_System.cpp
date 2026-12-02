#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
using namespace std;
//                 LIBRARY MANAGEMENT SYSTEM
const int LOAN_DAYS = 14;
const double FINE_PER_DAY = 10.0;
//                         STRUCTURES
struct Book {
    int id;
    string title;
    string author;
    string category;
    string isbn;
    bool available;
};
struct Member {
    int id;
    string name;
    string phone;
    string email;
};
struct Transaction {
    int transactionId;
    int bookId;
    int memberId;
    string issueDate;
    string dueDate;
    string returnDate;
    double fine;
    bool returned;
};
struct Reservation {
    int reservationId;
    int bookId;
    int memberId;
    string reservationDate;
    bool active;
};
//                   LIBRARY SYSTEM CLASS
class LibrarySystem {
private:
    vector<Book> books;
    vector<Member> members;
    vector<Transaction> transactions;
    vector<Reservation> reservations;
//                 Generate next IDs
    int getNextBookId() {
        int id = 1;
        for (const auto &b : books) {
            id = max(id, b.id + 1);
        }
        return id;
    }
    int getNextMemberId() {
        int id = 1;
        for (const auto &m : members) {
            id = max(id, m.id + 1);
        }
        return id;
    }
    int getNextTransactionId() {
        int id = 1;
        for (const auto &t : transactions) {
            id = max(id, t.transactionId + 1);
        }
        return id;
    }
    int getNextReservationId() {
        int id = 1;
        for (const auto &r : reservations) {
            id = max(id, r.reservationId + 1);
        }
        return id;
    }
    // Convert current date to YYYY-MM-DD
    string currentDate() {
        time_t now = time(nullptr);
        tm *localTime = localtime(&now);
        stringstream ss;
        ss << (localTime->tm_year + 1900) << "-"
           << setw(2) << setfill('0') << (localTime->tm_mon + 1)
           << "-"
           << setw(2) << setfill('0') << localTime->tm_mday;
        return ss.str();
    }
    // Add days to current date
    string addDays(int days) {
        time_t now = time(nullptr);
        now += static_cast<time_t>(days) * 24 * 60 * 60;
        tm *future = localtime(&now);
        stringstream ss;
        ss << (future->tm_year + 1900) << "-" << setw(2) << setfill('0') << future->tm_mon + 1<< "-"<< setw(2) << setfill('0') << future->tm_mday;
        return ss.str();
    }
    // Convert YYYY-MM-DD to time
    time_t dateToTime(const string &date) {
        tm timeInfo = {};
        char dash1, dash2;
        stringstream ss(date);
        ss >> timeInfo.tm_year >> dash1>> timeInfo.tm_mon >> dash2>> timeInfo.tm_mday;
        timeInfo.tm_year -= 1900;
        timeInfo.tm_mon -= 1;
        timeInfo.tm_hour = 0;
        timeInfo.tm_min = 0;
        timeInfo.tm_sec = 0;
        return mktime(&timeInfo);
    }
    // Calculate late days
    int calculateLateDays(const string &dueDate,const string &returnDate) {
        time_t due = dateToTime(dueDate);
        time_t returned = dateToTime(returnDate);
        double seconds = difftime(returned, due);
        int days = static_cast<int>(seconds / (24 * 60 * 60));
        if (days < 0)
            days = 0;
        return days;
    }
    // Find book
    Book* findBook(int id) {
        for (auto &b : books) {
            if (b.id == id)
                return &b;
        }
        return nullptr;
    }
    // Find member
    Member* findMember(int id) {

        for (auto &m : members) {

            if (m.id == id)
                return &m;
        }

        return nullptr;
    }

    // --------------------------------------------------------
    // Find transaction
    // --------------------------------------------------------

    Transaction* findTransaction(int id) {

        for (auto &t : transactions) {

            if (t.transactionId == id)
                return &t;
        }

        return nullptr;
    }

    // --------------------------------------------------------
    // Save Books
    // --------------------------------------------------------

    void saveBooks() {

        ofstream file("books.txt");
        for (const auto &b : books) {

            file << b.id << "|"
                 << b.title << "|"
                 << b.author << "|"
                 << b.category << "|"
                 << b.isbn << "|"
                 << b.available
                 << "\n";
        }

        file.close();
    }

    // --------------------------------------------------------
    // Load Books
    // --------------------------------------------------------

    void loadBooks() {
    ifstream file("books.txt");

    if (!file)
        return;

    string line;

    while (getline(file, line)) {
        // 1. Skip blank lines or trailing newlines
        if (line.empty()) 
            continue;

        stringstream ss(line);
        Book b;
        string idStr, availableStr;

        // 2. Read all fields into separate variables and verify success
        if (getline(ss, idStr, '|') &&
            getline(ss, b.title, '|') &&
            getline(ss, b.author, '|') &&
            getline(ss, b.category, '|') &&
            getline(ss, b.isbn, '|') &&
            getline(ss, availableStr)) {

            // 3. Safely convert string to int with try-catch
            try {
                b.id = stoi(idStr);
                b.available = (availableStr == "1" || availableStr == "1\r");
                books.push_back(b);
            } catch (const invalid_argument &e) {
                // Skips bad line if ID is not a valid integer
                continue; 
            } catch (const out_of_range &e) {
                // Skips bad line if ID number is too large for int
                continue; 
            }
        }
    }

    file.close();
}

    // --------------------------------------------------------
    // Save Members
    // --------------------------------------------------------

    void saveMembers() {

        ofstream file("members.txt");

        for (const auto &m : members) {

            file << m.id << "|"
                 << m.name << "|"
                 << m.phone << "|"
                 << m.email
                 << "\n";
        }

        file.close();
    }

    // --------------------------------------------------------
    // Load Members
    // --------------------------------------------------------

    void loadMembers() {

        ifstream file("members.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line)) {

            stringstream ss(line);

            Member m;

            getline(ss, line, '|');
            m.id = stoi(line);

            getline(ss, m.name, '|');
            getline(ss, m.phone, '|');
            getline(ss, m.email);

            members.push_back(m);
        }

        file.close();
    }

    // --------------------------------------------------------
    // Save Transactions
    // --------------------------------------------------------

    void saveTransactions() {

        ofstream file("transactions.txt");

        for (const auto &t : transactions) {

            file << t.transactionId << "|"
                 << t.bookId << "|"
                 << t.memberId << "|"
                 << t.issueDate << "|"
                 << t.dueDate << "|"
                 << t.returnDate << "|"
                 << t.fine << "|"
                 << t.returned
                 << "\n";
        }

        file.close();
    }

    // --------------------------------------------------------
    // Load Transactions
    // --------------------------------------------------------

    void loadTransactions() {

        ifstream file("transactions.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line)) {

            stringstream ss(line);

            Transaction t;

            getline(ss, line, '|');
            t.transactionId = stoi(line);

            getline(ss, line, '|');
            t.bookId = stoi(line);

            getline(ss, line, '|');
            t.memberId = stoi(line);

            getline(ss, t.issueDate, '|');
            getline(ss, t.dueDate, '|');
            getline(ss, t.returnDate, '|');

            getline(ss, line, '|');
            t.fine = stod(line);

            getline(ss, line);

            t.returned = (line == "1");

            transactions.push_back(t);
        }

        file.close();
    }

    // --------------------------------------------------------
    // Save Reservations
    // --------------------------------------------------------

    void saveReservations() {

        ofstream file("reservations.txt");

        for (const auto &r : reservations) {

            file << r.reservationId << "|"
                 << r.bookId << "|"
                 << r.memberId << "|"
                 << r.reservationDate << "|"
                 << r.active
                 << "\n";
        }

        file.close();
    }

    // --------------------------------------------------------
    // Load Reservations
    // --------------------------------------------------------

    void loadReservations() {

        ifstream file("reservations.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line)) {

            stringstream ss(line);

            Reservation r;

            getline(ss, line, '|');
            r.reservationId = stoi(line);

            getline(ss, line, '|');
            r.bookId = stoi(line);

            getline(ss, line, '|');
            r.memberId = stoi(line);

            getline(ss, r.reservationDate, '|');

            getline(ss, line);
            r.active = (line == "1");

            reservations.push_back(r);
        }

        file.close();
    }

public:

    // ========================================================
    // Constructor
    // ========================================================

    LibrarySystem() {

        loadBooks();
        loadMembers();
        loadTransactions();
        loadReservations();
    }

    // ========================================================
    // Save Everything
    // ========================================================

    void saveAll() {

        saveBooks();
        saveMembers();
        saveTransactions();
        saveReservations();
    }

    // ========================================================
    //                 BOOK MANAGEMENT
    // ========================================================

    void addBook() {

        Book b;

        b.id = getNextBookId();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Book Title: ";
        getline(cin, b.title);

        cout << "Enter Author: ";
        getline(cin, b.author);

        cout << "Enter Category: ";
        getline(cin, b.category);

        cout << "Enter ISBN: ";
        getline(cin, b.isbn);

        b.available = true;

        books.push_back(b);

        saveBooks();

        cout << "\nBook added successfully!";
    }

    void displayBooks() {

        if (books.empty()) {

            cout << "\nNo books available.";
            return;
        }

        cout << "\n================ BOOK LIST ================\n";

        cout << left
             << setw(6) << "ID"
             << setw(25) << "Title"
             << setw(20) << "Author"
             << setw(15) << "Category"
             << setw(18) << "ISBN"
             << setw(12) << "Status"
             << "\n";

        cout << string(96, '-') << "\n";

        for (const auto &b : books) {

            cout << left
                 << setw(6) << b.id
                 << setw(25) << b.title.substr(0,24)
                 << setw(20) << b.author.substr(0,19)
                 << setw(15) << b.category.substr(0,14)
                 << setw(18) << b.isbn.substr(0,17)
                 << setw(12)
                 << (b.available ? "Available" : "Issued")
                 << "\n";
        }
    }

    void updateBook() {

        int id;

        cout << "\nEnter Book ID to update: ";
        cin >> id;

        Book *b = findBook(id);

        if (!b) {

            cout << "\nBook not found.";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Title: ";
        getline(cin, b->title);

        cout << "Enter New Author: ";
        getline(cin, b->author);

        cout << "Enter New Category: ";
        getline(cin, b->category);

        cout << "Enter New ISBN: ";
        getline(cin, b->isbn);

        saveBooks();

        cout << "\nBook updated successfully.";
    }

    void deleteBook() {

        int id;

        cout << "\nEnter Book ID to delete: ";
        cin >> id;

        Book *b = findBook(id);

        if (!b) {

            cout << "\nBook not found.";
            return;
        }

        if (!b->available) {

            cout << "\nCannot delete an issued book.";
            return;
        }

        auto it = remove_if(
            books.begin(),
            books.end(),
            [id](const Book &b) {
                return b.id == id;
            }
        );

        books.erase(it, books.end());

        saveBooks();

        cout << "\nBook deleted successfully.";
    }

    // ========================================================
    //                 MEMBER MANAGEMENT
    // ========================================================

    void addMember() {

        Member m;

        m.id = getNextMemberId();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nEnter Member Name: ";
        getline(cin, m.name);

        cout << "Enter Phone: ";
        getline(cin, m.phone);

        cout << "Enter Email: ";
        getline(cin, m.email);

        members.push_back(m);

        saveMembers();

        cout << "\nMember registered successfully!";
        cout << "\nMember ID: " << m.id;
    }

    void displayMembers() {

        if (members.empty()) {

            cout << "\nNo members registered.";
            return;
        }

        cout << "\n================ MEMBER LIST ================\n";

        cout << left
             << setw(8) << "ID"
             << setw(25) << "Name"
             << setw(20) << "Phone"
             << setw(30) << "Email"
             << "\n";

        cout << string(83, '-') << "\n";

        for (const auto &m : members) {

            cout << left
                 << setw(8) << m.id
                 << setw(25) << m.name.substr(0,24)
                 << setw(20) << m.phone.substr(0,19)
                 << setw(30) << m.email.substr(0,29)
                 << "\n";
        }
    }

    void updateMember() {

        int id;

        cout << "\nEnter Member ID to update: ";
        cin >> id;

        Member *m = findMember(id);

        if (!m) {

            cout << "\nMember not found.";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Name: ";
        getline(cin, m->name);

        cout << "Enter New Phone: ";
        getline(cin, m->phone);

        cout << "Enter New Email: ";
        getline(cin, m->email);

        saveMembers();

        cout << "\nMember updated successfully.";
    }

    void deleteMember() {

        int id;

        cout << "\nEnter Member ID to delete: ";
        cin >> id;

        Member *m = findMember(id);

        if (!m) {

            cout << "\nMember not found.";
            return;
        }

        // Check active issued transaction
        for (const auto &t : transactions) {

            if (t.memberId == id && !t.returned) {

                cout << "\nCannot delete member because a book is currently issued.";
                return;
            }
        }

        auto it = remove_if(
            members.begin(),
            members.end(),
            [id](const Member &m) {
                return m.id == id;
            }
        );

        members.erase(it, members.end());

        saveMembers();

        cout << "\nMember deleted successfully.";
    }

    // ========================================================
    //                         SEARCH
    // ========================================================

    void searchBook() {

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        string keyword;

        cout << "\nEnter title, author, category or ISBN: ";
        getline(cin, keyword);

        bool found = false;

        cout << "\n================ SEARCH RESULT ================\n";

        for (const auto &b : books) {

            string data =
                b.title + " " +
                b.author + " " +
                b.category + " " +
                b.isbn;

            string dataLower = data;
            string keyLower = keyword;

            transform(
                dataLower.begin(),
                dataLower.end(),
                dataLower.begin(),
                ::tolower
            );

            transform(
                keyLower.begin(),
                keyLower.end(),
                keyLower.begin(),
                ::tolower
            );

            if (dataLower.find(keyLower) != string::npos) {

                cout << "\nBook ID: " << b.id;
                cout << "\nTitle: " << b.title;
                cout << "\nAuthor: " << b.author;
                cout << "\nCategory: " << b.category;
                cout << "\nISBN: " << b.isbn;
                cout << "\nStatus: "
                     << (b.available ? "Available" : "Issued");
                cout << "\n-----------------------------";

                found = true;
            }
        }

        if (!found)
            cout << "\nNo matching book found.";
    }

    // ========================================================
    //                       ISSUE BOOK
    // ========================================================

    void issueBook() {

        int bookId, memberId;

        displayBooks();

        cout << "\n\nEnter Book ID: ";
        cin >> bookId;

        Book *book = findBook(bookId);

        if (!book) {

            cout << "\nBook not found.";
            return;
        }

        if (!book->available) {

            cout << "\nBook is already issued.";
            return;
        }

        displayMembers();

        cout << "\nEnter Member ID: ";
        cin >> memberId;

        Member *member = findMember(memberId);

        if (!member) {

            cout << "\nMember not found.";
            return;
        }

        Transaction t;

        t.transactionId = getNextTransactionId();
        t.bookId = bookId;
        t.memberId = memberId;
        t.issueDate = currentDate();
        t.dueDate = addDays(LOAN_DAYS);
        t.returnDate = "";
        t.fine = 0;
        t.returned = false;

        transactions.push_back(t);

        book->available = false;

        saveAll();

        cout << "\nBook issued successfully!";
        cout << "\nTransaction ID: " << t.transactionId;
        cout << "\nIssue Date: " << t.issueDate;
        cout << "\nDue Date: " << t.dueDate;
    }

    // ========================================================
    //                       RETURN BOOK
    // ========================================================

    void returnBook() {

        int transactionId;

        cout << "\nEnter Transaction ID: ";
        cin >> transactionId;

        Transaction *t = findTransaction(transactionId);

        if (!t) {

            cout << "\nTransaction not found.";
            return;
        }

        if (t->returned) {

            cout << "\nThis book has already been returned.";
            return;
        }

        Book *book = findBook(t->bookId);

        if (!book) {

            cout << "\nBook record not found.";
            return;
        }

        string returnDate = currentDate();

        int lateDays =
            calculateLateDays(t->dueDate, returnDate);

        double fine = lateDays * FINE_PER_DAY;

        t->returnDate = returnDate;
        t->fine = fine;
        t->returned = true;

        book->available = true;

        saveAll();

        cout << "\nBook returned successfully!";
        cout << "\nReturn Date: " << returnDate;
        cout << "\nLate Days: " << lateDays;
        cout << "\nFine: Rs. " << fixed << setprecision(2)
             << fine;

        // Check active reservations
        for (const auto &r : reservations) {

            if (r.bookId == book->id && r.active) {

                cout << "\n\nThis book has an active reservation.";
                break;
            }
        }
    }

    // ========================================================
    //                     RESERVATION
    // ========================================================
    void reserveBook() {
        int bookId, memberId;
        cout << "\nEnter Book ID: ";
        cin >> bookId;
        Book *book = findBook(bookId);
        if (!book) {
            cout << "\nBook not found.";
            return;
        }
        if (book->available) {
            cout << "\nBook is currently available.";
            cout << "\nYou do not need to reserve it.";
            return;
        }
        cout << "Enter Member ID: ";
        cin >> memberId;
        Member *member = findMember(memberId);
        if (!member) {
            cout << "\nMember not found.";
            return;
        }
        // Check existing reservation
        for (const auto &r : reservations) {
            if (r.bookId == bookId &&
                r.memberId == memberId &&
                r.active) {
                cout << "\nMember already has an active reservation.";
                return;
            }
        }
        Reservation r;
        r.reservationId = getNextReservationId();
        r.bookId = bookId;
        r.memberId = memberId;
        r.reservationDate = currentDate();
        r.active = true;
        reservations.push_back(r);
        saveReservations();
        cout << "\nBook reserved successfully!";
        cout << "\nReservation ID: " << r.reservationId;
    }
    // ========================================================
    //                   VIEW RESERVATIONS
    // ========================================================
    void viewReservations() {
        if (reservations.empty()) {
            cout << "\nNo reservations available.";
            return;
        }
        cout << "\n============== RESERVATIONS ==============\n";
        for (const auto &r : reservations) {
            Book *book = findBook(r.bookId);
            Member *member = findMember(r.memberId);
            cout << "\nReservation ID: "<< r.reservationId;
            cout << "\nBook: "<< (book ? book->title : "Unknown");
            cout << "\nMember: "<< (member ? member->name : "Unknown");
            cout << "\nDate: "<< r.reservationDate;
            cout << "\nStatus: "<< (r.active ? "Active" : "Completed");
            cout << "\n-----------------------------";
        }
    }
    // ========================================================
    //                   VIEW TRANSACTIONS
    // ========================================================
    void viewTransactions() {
        if (transactions.empty()) {
            cout << "\nNo transactions available.";
            return;
        }
        cout << "\n================ TRANSACTIONS ================\n";
        for (const auto &t : transactions) {
            Book *book = findBook(t.bookId);
            Member *member = findMember(t.memberId);
            cout << "\nTransaction ID: "
                 << t.transactionId;
            cout << "\nBook: "
                 << (book ? book->title : "Unknown");
            cout << "\nMember: "
                 << (member ? member->name : "Unknown");
            cout << "\nIssue Date: "
                 << t.issueDate;
            cout << "\nDue Date: "
                 << t.dueDate;
            cout << "\nReturn Date: "
                 << (t.returned ? t.returnDate : "Not Returned");
            cout << "\nFine: Rs. "
                 << fixed << setprecision(2)
                 << t.fine;
            cout << "\nStatus: "
                 << (t.returned ? "Returned" : "Issued");
            cout << "\n-------------------------------";
        }
    }
    // ========================================================
    //                       REPORTS
    // ========================================================
    void reports() {
        int totalBooks = books.size();
        int availableBooks = 0;
        int issuedBooks = 0;
        int totalMembers = members.size();
        int returnedBooks = 0;
        int overdueTransactions = 0;
        double totalFines = 0;
        for (const auto &b : books) {
            if (b.available)
                availableBooks++;
            else
                issuedBooks++;
        }
        for (const auto &t : transactions) {
            if (t.returned)
                returnedBooks++;
            totalFines += t.fine;
            if (t.fine > 0)
                overdueTransactions++;
        }
        cout << "\n==============================================";
        cout << "\n              LIBRARY REPORT";
        cout << "\n==============================================";
        cout << "\nTotal Books: "
             << totalBooks;
        cout << "\nAvailable Books: "
             << availableBooks;
        cout << "\nIssued Books: "
             << issuedBooks;
        cout << "\nTotal Members: "
             << totalMembers;
        cout << "\nReturned Transactions: "
             << returnedBooks;
        cout << "\nOverdue Transactions: "
             << overdueTransactions;
        cout << "\nTotal Fines Generated: Rs. "
             << fixed << setprecision(2)
             << totalFines;
        cout << "\n==============================================";
    }
    // ========================================================
    //                  MAIN MENU
    // ========================================================
    void mainMenu() {
        int choice;
        do {
            cout << "\n\n==============================================";
            cout << "\n        LIBRARY MANAGEMENT SYSTEM";
            cout << "\n==============================================";
            cout << "\n1.  Add Book";
            cout << "\n2.  Display All Books";
            cout << "\n3.  Update Book";
            cout << "\n4.  Delete Book";
            cout << "\n5.  Search Book";
            cout << "\n6.  Add Member";
            cout << "\n7.  Display Members";
            cout << "\n8.  Update Member";
            cout << "\n9.  Delete Member";
            cout << "\n10. Issue Book";
            cout << "\n11. Return Book";
            cout << "\n12. Reserve Book";
            cout << "\n13. View Reservations";
            cout << "\n14. View Transactions";
            cout << "\n15. Generate Reports";
            cout << "\n16. Save Data";
            cout << "\n17. Logout";
            cout << "\n==============================================";
            cout << "\nEnter your choice: ";
            cin >> choice;
            switch (choice) {
                case 1:
                    addBook();
                    break;
                case 2:
                    displayBooks();
                    break;
                case 3:
                    updateBook();
                    break;
                case 4:
                    deleteBook();
                    break;
                case 5:
                    searchBook();
                    break;
                case 6:
                    addMember();
                    break;
                case 7:
                    displayMembers();
                    break;
                case 8:
                    updateMember();
                    break;
                case 9:
                    deleteMember();
                    break;
                case 10:
                    issueBook();
                    break;
                case 11:
                    returnBook();
                    break;
                case 12:
                    reserveBook();
                    break;
                case 13:
                    viewReservations();
                    break;
                case 14:
                    viewTransactions();
                    break;
                case 15:
                    reports();
                    break;
                case 16:
                    saveAll();
                    cout << "\nData saved successfully.";
                    break;
                case 17:
                    saveAll();
                    cout << "\nLogging out...";
                    break;
                default:
                    cout << "\nInvalid choice.";
            }
        } while (choice != 17);
    }
    // ========================================================
    //                         LOGIN
    // ========================================================
    bool login() {
        string username;
        string password;
        const string correctUsername = "admin";
        const string correctPassword = "admin123";
        cout << "\n==============================================";
        cout << "\n          LIBRARY MANAGEMENT SYSTEM";
        cout << "\n                 LOGIN";
        cout << "\n==============================================";
        cout << "\nUsername: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;
        if (username == correctUsername &&password == correctPassword) {
            cout << "\nLogin successful!";
            return true;
        }
        cout << "\nInvalid username or password.";
        return false;
    }
    //                         START
    void run() {
        if (login()) {
            mainMenu();
        }
    }
};
//                         MAIN
int main() {
    LibrarySystem library;
    library.run();
    return 0;
}