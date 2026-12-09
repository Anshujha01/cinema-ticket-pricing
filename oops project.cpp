// P128 - Cinema Ticket Pricing with Seat Classes (Version 3)
// OOP concepts: Inheritance, Virtual Functions, Function Overriding,
//               Constant Members, Constructors, Array of Objects
// New in v3: book many seats in one go + bookings saved in bookings.txt
//            (so seat availability is remembered even after you exit)

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

// ---------------------------------------------------------------
// Base class
// ---------------------------------------------------------------
class Ticket {
protected:
    string movie;
    int seatNo;
    int combo;                 // 0 = none, 1 = Popcorn+Coke, 2 = Large Combo
    const double GST_RATE;     // constant member (set only in constructor)

public:
    // Constructor (initializer list is needed because GST_RATE is const)
    Ticket(string m = "", int seat = 0, int c = 0)
        : movie(m), seatNo(seat), combo(c), GST_RATE(0.18) {}

    // Virtual function: base version = plain base fare + GST
    virtual double price() const {
        return 100.0 * (1 + GST_RATE);
    }

    virtual string className() const { return "Generic"; }
    virtual int classCode() const { return 0; }   // used for saving to file

    string getMovie() const { return movie; }
    int getSeat() const { return seatNo; }
    int getCombo() const { return combo; }
    double getGST() const { return GST_RATE; }

    virtual ~Ticket() {}       // virtual destructor
};

// ---------------------------------------------------------------
// Derived class 1: Standard
// ---------------------------------------------------------------
class StandardTicket : public Ticket {
    const double BASE_FARE;
    const double CONVENIENCE_FEE;

public:
    StandardTicket(string m, int seat, int c)
        : Ticket(m, seat, c), BASE_FARE(150), CONVENIENCE_FEE(20) {}

    // Overriding price()
    double price() const override {
        double comboCost = 0;
        if (combo == 1) comboCost = 150;
        else if (combo == 2) comboCost = 250;
        double subtotal = BASE_FARE + comboCost + CONVENIENCE_FEE;
        return subtotal * (1 + GST_RATE);
    }

    string className() const override { return "Standard"; }
    int classCode() const override { return 1; }
};

// ---------------------------------------------------------------
// Derived class 2: Premium
// ---------------------------------------------------------------
class PremiumTicket : public Ticket {
    const double BASE_FARE;
    const double CONVENIENCE_FEE;

public:
    PremiumTicket(string m, int seat, int c)
        : Ticket(m, seat, c), BASE_FARE(300), CONVENIENCE_FEE(30) {}

    double price() const override {
        double comboCost = 0;
        if (combo == 1) comboCost = 130;   // discounted combos
        else if (combo == 2) comboCost = 220;
        double subtotal = BASE_FARE + comboCost + CONVENIENCE_FEE;
        return subtotal * (1 + GST_RATE);
    }

    string className() const override { return "Premium"; }
    int classCode() const override { return 2; }
};

// ---------------------------------------------------------------
// Derived class 3: Recliner
// ---------------------------------------------------------------
class ReclinerTicket : public Ticket {
    const double BASE_FARE;
    const double CONVENIENCE_FEE;

public:
    ReclinerTicket(string m, int seat, int c)
        : Ticket(m, seat, c), BASE_FARE(500), CONVENIENCE_FEE(50) {}

    double price() const override {
        double comboCost = 0;
        if (combo == 1) comboCost = 0;     // basic combo free with recliner
        else if (combo == 2) comboCost = 150;
        double subtotal = BASE_FARE + comboCost + CONVENIENCE_FEE;
        return subtotal * (1 + GST_RATE);
    }

    string className() const override { return "Recliner"; }
    int classCode() const override { return 3; }
};

// Safe integer input: returns -1 if the user types a non-number
int readInt() {
    int x;
    cin >> x;
    if (cin.fail()) {
        if (cin.eof()) exit(0);    // input ended, stop the program
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return x;
}

// Creates the right ticket object for a class code (1, 2 or 3)
Ticket* createTicket(int type, string movie, int seat, int combo) {
    if (type == 1) return new StandardTicket(movie, seat, combo);
    if (type == 2) return new PremiumTicket(movie, seat, combo);
    if (type == 3) return new ReclinerTicket(movie, seat, combo);
    return nullptr;
}

// ---------------------------------------------------------------
// Booking: holds an array of base-class pointers (mixed tickets)
// ---------------------------------------------------------------
class Booking {
    static const int MAX = 100;
    Ticket* tickets[MAX];      // array of base-class pointers
    int count;

public:
    Booking() : count(0) {}

    // Is this seat already booked for this movie?
    bool isSeatBooked(string movie, int seat) const {
        for (int i = 0; i < count; i++) {
            if (tickets[i]->getMovie() == movie && tickets[i]->getSeat() == seat)
                return true;
        }
        return false;
    }

    bool addTicket(Ticket* t) {
        if (count >= MAX) return false;
        tickets[count++] = t;
        return true;
    }

    // Save all tickets to a file (one line per ticket)
    void saveToFile() const {
        ofstream out("bookings.txt");
        for (int i = 0; i < count; i++) {
            out << tickets[i]->classCode() << " "
                << tickets[i]->getMovie() << " "
                << tickets[i]->getSeat() << " "
                << tickets[i]->getCombo() << "\n";
        }
    }

    // Load tickets saved from an earlier run
    void loadFromFile() {
        ifstream in("bookings.txt");
        if (!in) return;               // no file yet = nothing to load
        int type, seat, combo;
        string movie;
        while (in >> type >> movie >> seat >> combo) {
            Ticket* t = createTicket(type, movie, seat, combo);
            if (t != nullptr && !addTicket(t)) delete t;
        }
    }

    // Show every seat booked for one movie
    void showBookedSeats(string movie) const {
        bool found = false;
        cout << "Booked seats for " << movie << ": ";
        for (int i = 0; i < count; i++) {
            if (tickets[i]->getMovie() == movie) {
                cout << tickets[i]->getSeat() << " ";
                found = true;
            }
        }
        if (!found) cout << "none";
        cout << "\n";
    }

    void printSummary() const {
        if (count == 0) {
            cout << "\nNo tickets booked.\n";
            return;
        }
        const string comboName[] = {"None", "Popcorn+Coke", "Large Combo"};
        double grand = 0;

        cout << "\n================ BOOKING SUMMARY ================\n";
        cout << left << setw(4) << "No" << setw(18) << "Movie"
             << setw(10) << "Class" << setw(6) << "Seat"
             << setw(15) << "Combo" << "Price(Rs)\n";
        cout << "-------------------------------------------------\n";

        for (int i = 0; i < count; i++) {
            // Runtime polymorphism: the correct price() is called
            double p = tickets[i]->price();
            grand += p;
            cout << left << setw(4) << i + 1
                 << setw(18) << tickets[i]->getMovie()
                 << setw(10) << tickets[i]->className()
                 << setw(6) << tickets[i]->getSeat()
                 << setw(15) << comboName[tickets[i]->getCombo()]
                 << fixed << setprecision(2) << p << "\n";
        }
        cout << "-------------------------------------------------\n";
        cout << "Total tickets : " << count << "\n";
        cout << "GST included  : " << tickets[0]->getGST() * 100 << "%\n";
        cout << "GRAND TOTAL   : Rs " << grand << "\n";
        cout << "=================================================\n";
    }

    ~Booking() {
        for (int i = 0; i < count; i++) delete tickets[i];
    }
};

// ---------------------------------------------------------------
// Books many seats (any number of persons) of one class in one go
// ---------------------------------------------------------------
void bookSeats(Booking& booking, int type) {
    string movie;
    int persons;

    cout << "Movie name (one word): ";
    cin >> movie;
    booking.showBookedSeats(movie);

    cout << "How many persons / seats? ";
    persons = readInt();
    if (persons < 1) {
        cout << "Invalid number.\n";
        return;
    }

    double groupTotal = 0;
    int done = 0;

    for (int p = 1; p <= persons; p++) {
        int seat, combo;
        cout << "\nPerson " << p << " of " << persons << "\n";

        // keep asking until a free seat is entered
        while (true) {
            cout << "  Seat number: ";
            seat = readInt();
            if (seat < 1) {
                cout << "  Invalid seat number.\n";
                continue;
            }
            if (booking.isSeatBooked(movie, seat)) {
                cout << "  Seat " << seat << " is already booked. Choose another seat.\n";
                continue;
            }
            break;
        }

        cout << "  Food combo (0 = None, 1 = Popcorn+Coke, 2 = Large Combo): ";
        combo = readInt();
        if (combo < 0 || combo > 2) {
            cout << "  Invalid combo, using None.\n";
            combo = 0;
        }

        Ticket* t = createTicket(type, movie, seat, combo);
        if (booking.addTicket(t)) {
            cout << "  Seat " << seat << " booked. Price: Rs "
                 << fixed << setprecision(2) << t->price() << "\n";
            groupTotal += t->price();
            done++;
        } else {
            cout << "  Booking is full!\n";
            delete t;
            break;
        }
    }

    booking.saveToFile();
    cout << "\n" << done << " seat(s) booked. Total for this booking: Rs "
         << fixed << setprecision(2) << groupTotal << "\n";
}

// ---------------------------------------------------------------
// main: simple menu
// ---------------------------------------------------------------
int main() {
    Booking booking;
    booking.loadFromFile();        // restore earlier bookings
    int choice;

    do {
        cout << "\n--- Cinema Ticket Booking ---\n";
        cout << "1. Book Standard seats\n";
        cout << "2. Book Premium seats\n";
        cout << "3. Book Recliner seats\n";
        cout << "4. Show booking summary\n";
        cout << "5. Check seat availability\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        choice = readInt();

        if (choice >= 1 && choice <= 3) {
            bookSeats(booking, choice);
        }
        else if (choice == 4) {
            booking.printSummary();
        }
        else if (choice == 5) {
            string movie;
            int seat;
            cout << "Movie name (one word): ";
            cin >> movie;
            cout << "Seat number: ";
            seat = readInt();

            if (booking.isSeatBooked(movie, seat))
                cout << "Seat " << seat << " for " << movie << " is BOOKED.\n";
            else
                cout << "Seat " << seat << " for " << movie << " is AVAILABLE.\n";
            booking.showBookedSeats(movie);
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    cout << "Thank you!\n";
    cout << "Press Enter to close...";
    cin.ignore(1000, '\n');
    cin.get();                     // keeps the window open so output stays visible
    return 0;
}