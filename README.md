# SMART CAMPUS PARKING SYSTEM

## Team Name: Alpha Architects

**Project Name:** Smart Campus Parking System

**Team Number:** 06\
**Batch:** 18

### Team Members, SAP IDs and Contributions

    S. No. Team Member            SAP ID Contribution
  -------- ----------------- ----------- ----------------------------------
         1 Anshika Dwivedi     590032202 Vehicle Registration
         2 Saket Mishra        590032178 Billing and Vehicle Exit
         3 Pavitra Sisodia     590038116 Parking Monitoring and Main Menu

------------------------------------------------------------------------

## 1. Problem Statement

Managing parking spaces in a campus can become difficult when multiple
vehicles enter and leave throughout the day. Manual parking management
may lead to duplicate vehicle entries, improper allocation of parking
spaces, and difficulty in calculating parking fees.

The Smart Campus Parking System is a menu-driven C program designed to
manage vehicle parking efficiently. It maintains 15 parking slots,
records vehicle registration numbers and types, prevents duplicate
entries, displays parking availability, and calculates parking charges
based on the exact parking duration.

## 2. Objectives

-   To manage a fixed capacity of 15 parking slots.
-   To register vehicles using their registration numbers.
-   To validate Indian vehicle registration number formats.
-   To prevent duplicate vehicle entries.
-   To assign the first available parking slot automatically.
-   To calculate parking charges according to vehicle type and parking
    duration.
-   To display occupied and available parking slots.
-   To search for vehicles currently parked on campus.

## 3. Features of the Program

  -----------------------------------------------------------------------
  Feature                             Description
  ----------------------------------- -----------------------------------
  Vehicle Entry                       Registers a vehicle and assigns an
                                      available parking slot.

  Vehicle Exit                        Removes a vehicle and generates its
                                      parking bill.

  Registration Validation             Checks the registration number
                                      format.

  Duplicate Prevention                Prevents an already parked vehicle
                                      from entering again.

  Parking Status                      Displays all 15 slots and their
                                      availability.

  Vehicle Search                      Searches for a vehicle using its
                                      registration number.

  Parked Vehicle List                 Displays all currently parked
                                      vehicles.

  Input Validation                    Handles invalid integer inputs and
                                      invalid vehicle types.

  Automatic Slot Allocation           Assigns the first available parking
                                      slot.

  Parking Full Detection              Displays a message when all 15
                                      slots are occupied.
  -----------------------------------------------------------------------

## 4. Parking Charges

The system applies different hourly rates according to vehicle type.

  Vehicle Type     Parking Rate
  -------------- --------------
  Bike                 ₹10/hour
  Car                  ₹20/hour
  Truck                ₹40/hour

### Exact Time Billing

The program calculates the parking fee according to the exact number of
minutes entered by the user.

**Formula:**

Parking Fee = (Parking Duration in Minutes × Hourly Rate) / 60

**Example:**

For a car parked for 90 minutes:

-   Hourly rate = ₹20
-   Duration = 90 minutes

Parking Fee = (90 × 20) / 60

**Total Parking Fee = ₹30.00**

The system does not round the duration up to the next hour.

## 5. Algorithm

1.  Start the program.

2.  Initialize all 15 parking slots as available.

3.  Display the parking rates and main menu.

4.  Accept the user's menu choice.

5.  Perform the selected operation:

    **Option 1 -- Vehicle Entry**

    -   Accept the vehicle registration number.
    -   Remove leading and trailing spaces.
    -   Convert the registration number into uppercase.
    -   Validate its format.
    -   Check whether the vehicle is already parked.
    -   Accept the vehicle type.
    -   Find the first available parking slot.
    -   Assign the vehicle to the slot and display its details.

    **Option 2 -- Vehicle Exit**

    -   Accept the vehicle registration number.
    -   Search for the vehicle.
    -   Accept the parking duration in minutes.
    -   Calculate the parking fee using the vehicle's hourly rate.
    -   Display the parking bill.
    -   Mark the parking slot as available.

    **Option 3 -- Display Parking Status**

    -   Display all 15 parking slots.
    -   Count occupied and available slots.
    -   Display the parking summary.

    **Option 4 -- Search Vehicle**

    -   Accept the registration number.
    -   Search for the vehicle.
    -   Display its details if found.

    **Option 5 -- Display Parked Vehicles**

    -   Display all currently parked vehicles.
    -   Display the total number of parked vehicles.

    **Option 6 -- Exit Program**

    -   Display the exit message.
    -   Terminate the program.

6.  If an invalid menu choice is entered, display an error message.

7.  Repeat the menu until the user chooses to exit.

8.  Stop.

## 6. Flowchart

The following flowchart illustrates the working of the Smart Campus
Parking System.

![Smart Campus Parking System Flowchart](flowchart.png)

## 7. C Programming Concepts Used

  -----------------------------------------------------------------------
  Concept                             Application in the Project
  ----------------------------------- -----------------------------------
  Structures                          `struct ParkingSlot` stores the
                                      slot number, vehicle number,
                                      vehicle type, and occupancy status.

  Arrays                              An array of 15 structures stores
                                      parking information.

  Functions                           Separate functions perform vehicle
                                      entry, exit, searching, billing,
                                      and display operations.

  Strings                             Registration numbers and vehicle
                                      types are stored and processed
                                      using character arrays.

  Loops                               `for` and `while` loops are used
                                      for searching, validation, and menu
                                      repetition.

  Conditional Statements              `if-else` and `switch-case` handle
                                      decisions and menu operations.

  Pointers                            Pointers are used in input handling
                                      and string processing.

  String Functions                    Functions such as `strcmp()`,
                                      `strcpy()`, `strlen()`, `strchr()`,
                                      and `strcspn()` are used for string
                                      manipulation.

  Character Handling                  `isalpha()`, `isdigit()`,
                                      `isspace()`, and `toupper()`
                                      validate and process characters.

  Input Conversion                    `strtol()` converts user input into
                                      integers safely.

  Error Handling                      `errno`, `ERANGE`, and integer
                                      limits help detect invalid numeric
                                      input.

  Switch-Case                         Handles the different operations
                                      selected from the main menu.
  -----------------------------------------------------------------------

### Important Header Files

-   `stdio.h` -- Input and output operations.
-   `string.h` -- String manipulation.
-   `stdlib.h` -- General utilities and `strtol()`.
-   `ctype.h` -- Character checking and conversion.
-   `errno.h` -- Error detection during numeric conversion.
-   `limits.h` -- Integer limits.

## 8. Important Functions

  -----------------------------------------------------------------------
  Function                            Purpose
  ----------------------------------- -----------------------------------
  `readLine()`                        Reads a complete line of input
                                      safely.

  `readInt()`                         Reads and validates integer input.

  `getParkingRate()`                  Returns the hourly rate according
                                      to vehicle type.

  `isValidRegistration()`             Validates the vehicle registration
                                      number.

  `initializeParking()`               Initializes all parking slots.

  `findVehicle()`                     Searches for a vehicle using its
                                      registration number.

  `findFreeSlot()`                    Finds the first available parking
                                      slot.

  `vehicleEntry()`                    Registers a vehicle and assigns a
                                      slot.

  `vehicleExit()`                     Generates the parking bill and
                                      frees the slot.

  `displayStatus()`                   Displays parking availability and
                                      occupancy.

  `searchVehicle()`                   Searches for a particular parked
                                      vehicle.

  `displayVehicles()`                 Displays all currently parked
                                      vehicles.

  `main()`                            Controls the menu and execution of
                                      the program.
  -----------------------------------------------------------------------

## 9. Compilation and Execution

### Requirements

-   GCC Compiler
-   C programming environment (Linux, Windows with GCC, or WSL)
-   Terminal or command prompt

### Steps to Compile

1.  Save the source code as `MinihackF.c`.
2.  Open the terminal in the directory containing the file.
3.  Compile the program using:

``` bash
gcc MinihackF.c -o parking
```

4.  Run the program:

``` bash
./parking
```

For Windows, run:

``` bash
parking.exe
```

## 10. Sample Test Cases and Outputs

The following are representative input/output cases based on the
program's statements and calculations. The prompts and results shown
should be compared with the output from your final compiled executable
before submission.

  -----------------------------------------------------------------------
  Test Case               Input / Condition       Expected Result
  ----------------------- ----------------------- -----------------------
  1\. Valid Vehicle Entry UP16AB1234, Car         Vehicle registered and
                                                  first available slot
                                                  assigned.

  2\. Invalid             123ABC                  Invalid vehicle
  Registration                                    registration message
                                                  displayed.

  3\. Duplicate Entry     Enter UP16AB1234 again  Duplicate vehicle
                                                  message displayed.

  4\. Invalid Vehicle     Enter Bus               Invalid vehicle type
  Type                                            message displayed;
                                                  program asks again.

  5\. Vehicle Exit        UP16AB1234, 90 minutes  Parking bill of ₹30.00
                                                  generated for a car.

  6\. Vehicle Search      Search for a parked     Vehicle details
                          vehicle                 displayed.

  7\. Vehicle Not Found   Search for an           Vehicle not found
                          unregistered vehicle    message displayed.

  8\. Parking Full        Attempt entry when all  PARKING FULL message
                          15 slots are occupied   displayed.

  9\. Invalid Duration    Enter 0 or a negative   Duration validation
                          duration                message displayed.

  10\. Invalid Menu       Enter an unsupported    Invalid choice message
  Choice                  menu number             displayed.
  -----------------------------------------------------------------------

### Sample Output 1: Successful Vehicle Entry

``` text
Enter vehicle registration number: UP16AB1234
Enter vehicle type (Car/Bike/Truck): Car

Vehicle successfully registered!
Vehicle Type: CAR
Assigned Slot: 1
Parking Rate: Rs. 20/hour
```

### Sample Output 2: Parking Bill

``` text
Enter vehicle registration number: UP16AB1234
Enter parking duration in minutes: 90

========== PARKING BILL ==========
Vehicle Number : UP16AB1234
Vehicle Type   : CAR
Parking Slot   : 1
Duration       : 90 minutes
Rate           : Rs. 20/hour
Billing Method : Exact Time Billing
Total Fee      : Rs. 30.00
==================================
Vehicle exited successfully!
Parking slot is now available.
```

### Sample Output 3: Parking Status

``` text
========== PARKING STATUS ==========
Slot 01 : AVAILABLE
Slot 02 : AVAILABLE
Slot 03 : AVAILABLE
...
Slot 15 : AVAILABLE
------------------------------------
Total Slots     : 15
Occupied Slots  : 0
Available Slots : 15
====================================
```

## 11. Conclusion

The Smart Campus Parking System provides a simple and organized method
of managing campus parking through a menu-driven C program. It
demonstrates the practical application of structures, arrays, functions,
loops, conditional statements, string handling, pointers, and input
validation.

The project helps reduce manual parking management work by providing
automatic slot allocation, duplicate vehicle detection, vehicle
searching, parking status monitoring, and exact-time parking fee
calculation.

------------------------------------------------------------------------

**Project:** Smart Campus Parking System\
**Team:** Alpha Architects\
**Team Number:** 06\
**Batch:** 18\
**Programming Language:** C
