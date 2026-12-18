# Flight Management System - Final Project

**Integrated Flight Management System (BST + Priority Queue + Graph)**

Course: Data Structures and Algorithms
Students: Khushbakht Nasr, Saleha Ali
Roll No: F25BSCS084-108

A console-based C++ application that combines three data structures into one system:

| Part | Data structure | Purpose |
|------|----------------|---------|
| Flight records | Binary Search Tree (BST) | Store, search, delete and list flights by Flight ID |
| Runway queue | Max heap (priority queue) | Decide which waiting flight takes off next |
| Airport network | Graph (adjacency lists, undirected, weighted) | Store airports and routes, find reachable airports and routes |

## Files

| File | Description |
|------|-------------|
| `main.cpp` | `FlightManagementSystem` class, menu and `main()` |
| `FlightBST.h` | `Flight` struct, BST (`fms` class), sorted list for the time-range feature |
| `FlightQueue.h` | `max_heap` and the priority-queue `FMS` class (stores pointers to BST flights) |
| `AirportGraph.h` | `Graph` class: airports, routes, BFS and DFS |
| `flights.txt` | Sample flight records (loaded at startup, saved on exit) |
| `routes.txt` | Sample airport routes (loaded at startup, saved on exit) |
| `README.md` | This file |

## How the Three Parts Work Together

- At startup, flights are loaded from `flights.txt` into the BST and routes from `routes.txt` into the graph.
- Every flight with status **Scheduled**, **Delayed** or **Emergency** is then registered in the heap (up to 10 flights). The heap stores pointers to the BST records, so both always see the same data.
- **Add Flight** checks the graph first: a flight is only added if a direct route exists between its source and destination. If not, the fewest-stops connecting route is suggested. If the heap is full, the new BST record is rolled back.
- **Cancel Flight** removes the flight from both the heap and the BST.
- **Clear Flight for Takeoff** removes the top flight from the heap and marks it `Departed` (priority score becomes 0).
- Fewest-stops route search also lists waiting flights on each leg, using the BST.

## Menu

```
FLIGHT RECORDS (BST)
1.  Add Flight
2.  Search Flight
3.  Cancel Flight
4.  Display All Flights
5.  Search Flights by ID Range
6.  Count Flights by Destination

PRIORITY QUEUE (HEAP)
7.  Register Waiting Flight
8.  View Next Flight
9.  Clear Flight for Takeoff
10. Declare Emergency
11. Report Flight Delay
12. Display Departure Board

AIRPORT NETWORK (GRAPH)
13. Add Airport / Route / Display Network
14. Find Reachable Airports (BFS)
15. Find Routes Between Airports (fewest stops or all routes)
16. Surprise Feature (flights departing within the next N hours)

0.  Save and Exit
```

## Priority Rules

| Status | Base score | Final score |
|--------|-----------|-------------|
| Scheduled | 100 | 100 + delay minutes |
| Delayed | 200 | 200 + delay minutes |
| Emergency | 300 | 300 + delay minutes |
| Landed / Cancelled / Departed | - | 0 (not in the queue) |

Ties are broken by earlier departure time, then smaller Flight ID. Delay minutes can be at most 99.

## Data File Formats

### `flights.txt`

The first line is a header. Each following line is one flight:

```
Flight_ID,Source,Destination,Airline,Departure_Time,Arrival_Time,Duration,Ticket_Price,Status,Delay,Score
201,Lahore,Karachi,PIA,06:30,08:30,02:00,18000,Scheduled,0,100
```

- Times and duration use `HH:MM`.
- Status is one of `Scheduled`, `Delayed`, `Emergency`, `Landed`, `Cancelled`, `Departed`.
- The score is recalculated when loading.

### `routes.txt`

The first line is a header. Each following line is one two-way route:

```
Airport1,Airport2,Distance
Lahore,Islamabad,270
```

- Distance is in km. Routes are undirected, so each pair is listed once.
- A maximum of 20 airports is supported.

> **Note:** The sample data in `flights.txt` and `routes.txt` is made up for testing. Replace it with your own records if you have them.

## Build and Run

Requires a C++ compiler (C++11 or later). Keep all `.cpp`, `.h` and `.txt` files in the same folder.

```bash
g++ main.cpp -o fms
./fms
```

On Windows:

```bash
g++ main.cpp -o fms.exe
fms.exe
```

> **Note:** The Surprise Feature (option 16) uses `localtime_s`, which is available on Windows (MSVC / MinGW). On Linux/macOS, the POSIX equivalent is `localtime_r`, so compile on Windows as written.

## Input Notes

- Values are read with `cin >>`, so they cannot contain spaces (use `Air_Blue`, not `Air Blue`).
- Airport names in `routes.txt` must match the `Source` and `Destination` names used in `flights.txt`.
- Choosing `0` saves all flights and routes back to `flights.txt` and `routes.txt`.
