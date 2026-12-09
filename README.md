# P128 - Cinema Ticket Pricing with Seat Classes

A simple console application in C++ that prices cinema tickets by seat class (Standard, Premium, Recliner), adds food combos, convenience fees and GST, and prevents the same seat from being booked twice.

**Domain:** Entertainment
**Language:** C++ (C++11 or later)
**File:** `cinema_tickets_v3.cpp`

---

## Features

- Three seat classes with different fares, food-combo rates and convenience fees
- Book any number of seats (persons) in one booking
- Seat availability check, so a seat cannot be booked twice for the same movie
- Booking summary with per-ticket price and grand total
- Bookings are saved to `bookings.txt` and restored when the program restarts
- Input validation for wrong numbers and letters

---

## OOP Concepts Used

| Concept | Where it is used |
|---|---|
| Inheritance | `StandardTicket`, `PremiumTicket` and `ReclinerTicket` inherit from `Ticket` |
| Virtual functions | `price()`, `className()` and `classCode()` are `virtual` in `Ticket`, along with the destructor |
| Function overriding | Each derived class overrides `price()` with its own pricing rules |
| Constant members | `const double GST_RATE` in `Ticket`, and const `BASE_FARE` and `CONVENIENCE_FEE` in each derived class |
| Constructors | Initializer-list constructors in every class (required to set `const` members) |
| Array of objects | `Ticket* tickets[MAX]` in `Booking` holds a mix of all three ticket types |
| Base-class pointers (polymorphism) | `Booking::printSummary()` calls `tickets[i]->price()` and the correct version runs for each ticket |

---

## Classes

| Class | Role |
|---|---|
| `Ticket` | Base class. Stores movie, seat number, combo and the constant GST rate. Has the virtual `price()` |
| `StandardTicket` | Derived class with Standard rates |
| `PremiumTicket` | Derived class with Premium rates |
| `ReclinerTicket` | Derived class with Recliner rates |
| `Booking` | Holds the array of ticket pointers, checks seats, prints the summary, saves and loads the file |

---

## Pricing

Final price of one ticket:

```
price = (base fare + combo cost + convenience fee) x (1 + GST)
```

GST rate is **18%**.

| Class | Base fare | Convenience fee | Popcorn+Coke | Large Combo |
|---|---|---|---|---|
| Standard | Rs 150 | Rs 20 | Rs 150 | Rs 250 |
| Premium | Rs 300 | Rs 30 | Rs 130 | Rs 220 |
| Recliner | Rs 500 | Rs 50 | Free | Rs 150 |

Example: a Standard ticket with Popcorn+Coke is (150 + 150 + 20) x 1.18 = **Rs 377.60**.

These rates are sample values. To change them, edit the numbers in the constructors and `price()` functions of each derived class. To change GST, edit `0.18` in the `Ticket` constructor.

---

## How to Compile and Run

**Linux / macOS / Windows (MinGW):**

```
g++ -std=c++11 cinema_tickets_v3.cpp -o cinema
./cinema          (on Windows: cinema.exe)
```

You can also open the file in Code::Blocks, Dev-C++ or Visual Studio and run it.

---

## How to Use

When the program starts, the menu appears:

```
1. Book Standard seats
2. Book Premium seats
3. Book Recliner seats
4. Show booking summary
5. Check seat availability
0. Exit
```

**Booking seats (options 1 to 3)**
1. Enter the movie name (one word, for example `Avatar`).
2. The program lists seats already booked for that movie.
3. Enter the number of persons.
4. For each person, enter a seat number and a food combo (0 = None, 1 = Popcorn+Coke, 2 = Large Combo).
5. If a seat is already taken, the program asks for another one.

**Booking summary (option 4)** shows all tickets, the GST rate and the grand total.

**Check seat availability (option 5)** shows whether a seat is BOOKED or AVAILABLE and lists all booked seats for that movie.

---

## Sample Output

```
--- Cinema Ticket Booking ---
Enter choice: 2
Movie name (one word): Avatar
Booked seats for Avatar: none
How many persons / seats? 3

Person 1 of 3
  Seat number: 10
  Food combo (0 = None, 1 = Popcorn+Coke, 2 = Large Combo): 1
  Seat 10 booked. Price: Rs 542.80
...
3 seat(s) booked. Total for this booking: Rs 1581.20

================ BOOKING SUMMARY ================
No  Movie             Class     Seat  Combo          Price(Rs)
-------------------------------------------------
1   Avatar            Premium   10    Popcorn+Coke   542.80
2   Avatar            Premium   11    None           389.40
3   Avatar            Premium   12    Large Combo    649.00
-------------------------------------------------
Total tickets : 3
GST included  : 18.00%
GRAND TOTAL   : Rs 1581.20
=================================================
```

---

## Saved Data

Bookings are stored in `bookings.txt` in the folder where you run the program. Each line is:

```
<class code> <movie> <seat> <combo>
```

where class code 1 = Standard, 2 = Premium, 3 = Recliner. Delete this file to start with no bookings.

---

## Limitations

- Movie names must be a single word (no spaces).
- At most 100 tickets can be stored.
- There is no seat map or show timing, only movie name and seat number.
