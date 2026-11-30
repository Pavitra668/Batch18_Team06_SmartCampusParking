# Smart Campus Parking System

**Mini Hackathon – C Programming Lab**
**Problem 5: Smart Campus Parking System**

---

## 1. Team Details

| Field | Details |
|---|---|
| Team Number | `<Team No.>` |
| Batch | `<Batch>` |
| Member 1 | `<Name> (<Roll No.>)` |
| Member 2 | `<Name> (<Roll No.>)` |
| Member 3 | `<Name> (<Roll No.>)` |
| Faculty | `<Faculty Name>` |

---

## 2. Problem Statement

Design a parking management program that tracks vehicle entry, exit and available parking spaces in a campus parking area.

**Requirements covered**

- Maintain a fixed number of parking spaces (15 slots).
- Record vehicle registration numbers and simplified parking durations (entered in minutes).
- Calculate parking charges based on duration.
- Prevent duplicate entry and report when the parking area is full.

**Expected output:** parking availability, vehicle status and parking fee.

---

## 3. Objectives

- Replace a manual gate register with a simple, reliable menu-driven program.
- Apply core C concepts (structures, arrays, strings, functions, loops, conditionals) to a real campus problem.
- Handle wrong or unexpected input without crashing.
- Work as a team: planning, coding, testing and documenting together.

---

## 4. Features

| # | Menu Option | What it does |
|---|---|---|
| 1 | Vehicle Entry | Registers a vehicle, validates the number and type, and assigns the first free slot |
| 2 | Vehicle Exit | Finds the vehicle, takes the duration in minutes, prints a bill and frees the slot |
| 3 | Display Parking Status | Shows all 15 slots as occupied or available, with a count summary |
| 4 | Search Vehicle | Finds a vehicle by registration number and shows its slot, type and rate |
| 5 | Display Parked Vehicles | Lists all vehicles currently parked and their total |
| 6 | Exit Program | Ends the program |

**Parking rates**

| Vehicle Type | Rate |
|---|---|
| Bike | Rs. 10 per hour |
| Car | Rs. 20 per hour |
| Truck | Rs. 40 per hour |

**Billing method:** Exact Time Billing

```
Fee = (duration in minutes x hourly rate) / 60
```

Example: a car parked for 90 minutes pays (90 x 20) / 60 = **Rs. 30.00**.

**Input validation**

- Registration number: cannot be empty and must be shorter than 20 characters.
- Registration number is stored in uppercase, with leading and trailing spaces removed at entry.
- Vehicle type: only Car, Bike or Truck is accepted (any letter case); otherwise it asks again.
- Duplicate vehicles are rejected.
- A full parking area shows `PARKING FULL!`.
- Menu choice and duration must be valid whole numbers; letters and empty input are rejected.
- Duration must be greater than zero.
- Over-long input is discarded safely, so it never overflows a buffer or spills into the next question.

---

## 5. Algorithm

1. Start. Mark all 15 slots as empty.
2. Display the welcome screen and the rate list.
3. Repeat until the user chooses Exit:
   1. Show the main menu and read the choice (re-ask if it is not a valid integer).
   2. **If Entry:**
      1. Read the registration number, trim spaces, convert to uppercase.
      2. If it is empty or too long, show an error and return to the menu.
      3. If the vehicle is already parked, show an error and return to the menu.
      4. Read the vehicle type until it is Car, Bike or Truck.
      5. Find the first free slot. If none, print `PARKING FULL!`.
      6. Otherwise store the vehicle in that slot and print the slot number and rate.
   3. **If Exit:**
      1. Read the registration number and convert to uppercase.
      2. If not found, show an error and return to the menu.
      3. Read the duration in minutes; if it is zero or negative, show an error.
      4. Calculate the fee as `minutes x rate / 60`, print the bill, and free the slot.
   4. **If Display Status:** print every slot and the counts of occupied and available slots.
   5. **If Search:** read the registration number, look it up, and print its details or "not found".
   6. **If Display Vehicles:** print only occupied slots and the total.
   7. **If any other number:** print "Invalid choice".
4. Stop.

---

## 6. Flowchart

```mermaid
flowchart TD
    A([Start]) --> B[Initialize 15 slots as empty]
    B --> C[Show welcome screen and rates]
    C --> D[Show main menu and read choice]
    D --> E{Choice?}

    E -->|1 Entry| F[Read registration number<br/>trim spaces and uppercase]
    F --> G{Empty or too long?}
    G -->|Yes| H[Print Invalid registration number]
    G -->|No| I{Already parked?}
    I -->|Yes| J[Print already parked]
    I -->|No| K[Read vehicle type until valid]
    K --> L{Free slot available?}
    L -->|No| M[Print PARKING FULL]
    L -->|Yes| N[Store vehicle in slot<br/>print slot and rate]

    E -->|2 Exit| O[Read registration number<br/>convert to uppercase]
    O --> P{Vehicle found?}
    P -->|No| Q[Print Vehicle not found]
    P -->|Yes| R[Read duration in minutes]
    R --> S{Minutes greater than 0?}
    S -->|No| T[Print duration error]
    S -->|Yes| U[Fee = minutes x rate / 60<br/>print bill and free slot]

    E -->|3 Status| V[Print all slots and counts]
    E -->|4 Search| W[Read number and show details or not found]
    E -->|5 Parked list| X[Print occupied slots and total]
    E -->|Other number| Y[Print Invalid choice]
    E -->|6 Exit program| Z([Stop])

    H --> D
    J --> D
    M --> D
    N --> D
    Q --> D
    T --> D
    U --> D
    V --> D
    W --> D
    X --> D
    Y --> D
```

---

## 7. C Programming Concepts Used

| Concept | Where it is used |
|---|---|
| Variables and data types | `int`, `char`, `long`, `double` for slots, text, numbers and fees |
| Operators | Arithmetic for the fee, logical `&&`, `||`, `!` and relational checks in validation |
| Conditional statements | `if`, `else if` and `else` for validation, billing and slot checks |
| `switch-case` | Main menu handling in `main()` |
| Loops | `while(1)` for the menu and input retries; `for` for scanning the 15 slots |
| Arrays | Global array `parking[15]` of slots |
| Structures | `struct ParkingSlot` holds slot number, registration, type and occupied flag |
| Strings | `fgets`, `strcmp`, `strcpy`, `strlen`, `strchr`, `strcspn`, `memmove`, `toupper` |
| Functions | `readLine`, `readInt`, `getParkingRate`, `initializeParking`, `findVehicle`, `findFreeSlot`, `vehicleEntry`, `vehicleExit`, `displayStatus`, `searchVehicle`, `displayVehicles` |
| Input validation | `fgets` with buffer flush, and `strtol` with `errno` to reject non-numeric input |
| Pointers (basic use) | `char *` parameters, and `end` pointer used with `strtol` |
| Macros | `#define` for `MAX_SLOTS`, `VEHICLE_LENGTH`, `TYPE_LENGTH` |

---

## 8. How to Compile and Run

**Requirements:** a C compiler such as GCC.

```bash
# Compile
gcc -Wall -Wextra -o parking parking.c

# Run (Linux / macOS)
./parking

# Run (Windows)
parking.exe
```

> Replace `parking.c` with the name of your source file if it is different.

---

## 9. Sample Test Cases

The "Actual Output" column shows what the program printed when each test was run.

### 9.1 Normal inputs

| # | Test | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|---|
| 1 | Register a car | Entry; `UK07AB1234`; `car` | Registered as CAR, slot 1, Rs. 20/hour | `Vehicle successfully registered!` `Vehicle Type: CAR` `Assigned Slot: 1` `Parking Rate: Rs. 20/hour` | Pass |
| 2 | Car bill | Exit; `UK07AB1234`; `90` | Fee Rs. 30.00 and slot freed | `Total Fee : Rs. 30.00` `Vehicle exited successfully!` | Pass |
| 3 | Bike bill | Entry `DL01X1` `bike`; Exit `DL01X1`, `30` | Rs. 10/hour, fee Rs. 5.00 | `Rate : Rs. 10/hour` `Total Fee : Rs. 5.00` | Pass |
| 4 | Truck bill | Entry `TR55` `truck`; Exit `TR55`, `120` | Rs. 40/hour, fee Rs. 80.00 | `Rate : Rs. 40/hour` `Total Fee : Rs. 80.00` | Pass |
| 5 | Lowercase registration | Entry `mh12ab1` `bike`; Search `MH12AB1` | Stored in uppercase and found in slot 1 | `Vehicle Found!` `Registration Number: MH12AB1` `Parking Slot: 1` | Pass |
| 6 | Empty parking list | Option 5 on a fresh start | No vehicles message, count 0 | `No vehicles currently parked.` `Total Parked Vehicles: 0` | Pass |

### 9.2 Boundary cases

| # | Test | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|---|
| 7 | Last slot used | Park 15 vehicles `V1` to `V15` | All 15 slots OCCUPIED, 0 available | `Occupied Slots : 15` `Available Slots : 0` | Pass |
| 8 | Parking full | Park a 16th vehicle `V16` | Parking full message, vehicle not added | `PARKING FULL!` | Pass |
| 9 | Registration at length limit | 20-character registration | Rejected (must be shorter than 20 characters) | `Invalid registration number!` | Pass |
| 10 | Smallest valid duration | Entry `Q1` `bike`; Exit `Q1`, `1` | Fee = 10 / 60 = Rs. 0.17 | `Total Fee : Rs. 0.17` | Pass |

### 9.3 Invalid inputs

| # | Test | Input | Expected Output | Actual Output | Result |
|---|---|---|---|---|---|
| 11 | Empty registration | Entry; press Enter only | Error, back to menu | `Invalid registration number!` | Pass |
| 12 | Duplicate vehicle | Entry `AB12` `car`; Entry `ab12` again | Duplicate rejected (also in lowercase) | `This vehicle is already parked!` | Pass |
| 13 | Invalid vehicle type | Entry `XY1`; type `bus`, then `car` | Error, asks again, then accepts `car` | `Invalid vehicle type! Enter Car, Bike or Truck.` then registered | Pass |
| 14 | Vehicle not found (exit) | Exit; `ZZ99` | Not found message | `Vehicle not found!` | Pass |
| 15 | Vehicle not found (search) | Search; `ZZ99` | Not found message | `Vehicle not found in parking!` | Pass |
| 16 | Non-numeric duration | Exit a parked vehicle; duration `abc` | Error, asks again | `Invalid input! Enter a valid integer.` | Pass |
| 17 | Zero duration | Exit a parked vehicle; duration `0` | Error, vehicle stays parked | `Duration must be greater than zero!` | Pass |
| 18 | Invalid menu number | Menu choice `9` | Invalid choice message | `Invalid choice! Try again.` | Pass |
| 19 | Letters as menu choice | Menu choice `x` | Error, asks again | `Invalid input! Enter a valid integer.` | Pass |

---

## 10. Limitations and Possible Improvements

- Duration is entered manually in minutes (simplified duration, as allowed by the problem statement). It could be calculated automatically using `time()`.
- Data is kept in memory only, so it is lost when the program closes. File handling could save it.
- Spaces are trimmed at entry but not at exit or search, so the registration number should be typed without extra spaces when exiting or searching.
- The vehicle type is asked before the program checks whether the parking is full.

---

## 11. Repository Contents

```
.
├── parking.c     # C source code
└── README.md     # Project documentation
```

---

## 12. Team Contributions

| Member | Contribution |
|---|---|
| `<Name 1>` | `<e.g. entry/exit logic and fee calculation>` |
| `<Name 2>` | `<e.g. input validation and testing>` |
| `<Name 3>` | `<e.g. display/search functions, README and flowchart>` |
