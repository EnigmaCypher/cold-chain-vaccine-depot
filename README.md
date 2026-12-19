# Cold Chain - Vaccine Depot Management System

FCP (C++) Lab semester project, Fall 2026.
A console program for the Quetta Divisional Vaccine Cold Store: login, stock, fridges,
expiry, BHU demand, monthly allocation, cold boxes, van trips, audit log and reports.

## How to run

```
g++ -std=c++17 -o cold_chain cold_chain.cpp
./cold_chain
```

Keep the six input files in the same folder as the program:
`users.txt`, `inventory.txt`, `temp_log.txt`, `bhus.txt`, `requests.txt`, `distances.txt`.

## How the code is laid out

`cold_chain.cpp` is one file, in this order:

1. Constants (every rule value has a name)
2. Function prototypes, grouped by module
3. `main` - only the login loop
4. Helpers (trim, upper, safe number input, ...)
5. Module 1 to Module 12, one after another
6. The main menu

| Module | What it does |
|---|---|
| 1 | Login, password rules, locking, users |
| 2 | Batch code decoder |
| 3 | Inventory (dynamic arrays) |
| 4 | Search (recursive pattern match) |
| 5 | Fridge temperatures |
| 6 | Expiry and stock health |
| 7 | BHUs and demand |
| 8 | Monthly allocation |
| 9 | Cold boxes (recursive search) |
| 10 | Van trips (recursive route search) and dispatch |
| 11 | Audit log and undo |
| 12 | Monthly report |
