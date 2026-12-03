# RED FORCE — Bus Route and Passenger Reservation System

## 1. Project title and problem statement

**Course:** Programming in C | **Semester:** I, B.Tech. CSE | **Batch:** 16

Develop a menu-driven C console application to manage bus routes, travel schedules, passengers and seat reservations. The system must prevent double booking and overbooking, generate unique booking IDs and tickets, restore seats after cancellation, and preserve records using local files without a database or GUI.

## 2. Team details

**Team name:** RED FORCE

| Team member | SAP ID | Presentation responsibility |
|---|---|---|
| Arvind Kumar | 590042201 | Architecture, routes and seat availability |
| Rudra Pratap Singh | 590032811 | Passenger registration, booking, validation and tickets |
| Trishil Chauhan | 590033027 | Cancellation, reports, files and testing |

## 3. Objectives and features

- Manage bus routes, travel dates, departure/arrival times, capacity and fares.
- Search routes by source and destination, ignoring letter case.
- Display available and reserved seats (`XX` indicates occupied seats).
- Register passenger name, age, gender and contact during booking.
- Reserve 1–20 individual seats per booking, subject to availability.
- Prevent occupied seats and repeated seat selections within one booking.
- Generate unique booking IDs and calculate total fare at booking time.
- Display/export tickets, search bookings by ID and retain cancelled records.
- Generate passenger/revenue reports and a console dashboard.
- Save and reload records using local text files.

### Main menu

| Option | Operation | Option | Operation |
|---|---|---|---|
| 1 | Add bus | 2 | Display routes |
| 3 | Search buses | 4 | Check seats |
| 5 | Book ticket | 6 | Display/export ticket |
| 7 | Cancel ticket | 8 | Display all bookings |
| 9 | Search booking | 10 | Modify bus |
| 11 | Passenger/revenue report | 12 | Dashboard |
| 13 | Save records | 14 | Reload records |
| 0 | Save and exit | | |

## 4. Algorithm and pseudocode

### Main algorithm

1. Start and load saved bus, passenger, booking and counter records.
2. Display the menu and accept a validated choice (0–14).
3. Execute the selected function using a switch statement.
4. Return to the menu after the operation.
5. On option 0, save records, release allocated memory and exit.

### Booking algorithm (`reserve()`)

```text
READ bus ID
IF bus does not exist: reject and return
available = seatsLeft(bus ID)
IF available == 0: return
READ seat count (1–20)
IF count > available: reject and return
ALLOCATE seat array using calloc
FOR each required seat:
    READ seat number within bus capacity
    IF occupied(bus ID, seat) OR already selected in this booking:
        ask for another seat
    ELSE store seat number
READ and validate passenger name, age, gender and contact
 total = count * bus fare
ASK for confirmation
IF declined: free temporary seats and return
GROW passenger and booking arrays using realloc
ASSIGN passenger ID and booking ID using incrementing counters
STORE booking with selected seats, total fare and ACTIVE status
DISPLAY ticket and save records
```

### Cancellation and seat availability

Find the booking by ID; reject unknown or already cancelled bookings. Ask for confirmation, then mark the booking `CANCELLED` and save. The seat-check functions count only `ACTIVE` bookings, so cancelled seats become available without deleting booking history.

```text
available seats = bus capacity - active reserved seats
occupancy (%) = 100 * active reserved seats / total capacity
active revenue = sum of total fares of ACTIVE bookings
```

## 5. C programming concepts used

| Concept | Application |
|---|---|
| Structures and typedef | Bus, Passenger and Booking records |
| Arrays and strings | Record collections, seat numbers, names and routes |
| Pointers | Access records and dynamically allocated seat arrays |
| Dynamic memory | calloc, realloc and free for variable-size records |
| Functions and modular programming | Separate booking, routes, reports and storage |
| enum | ACTIVE and CANCELLED booking status |
| Loops and conditions | Linear searches, duplicate checks and validation |
| switch | Main menu dispatch |
| static and extern | Internal helpers and shared declarations |
| const | Read-only function parameters |
| String functions | strlen, strcmp where applicable, character validation with isdigit/tolower |
| File handling | fopen, fprintf, fgets and fclose for text records |

### Source files

| File | Purpose |
|---|---|
| `main.c` | Menu and application loop |
| `project.h` | Shared structures and declarations |
| `bus.c` | Bus management, route search, occupied(), seatsLeft() and seat map |
| `reservation.c` | Passenger validation, booking, cancellation and ticket export |
| `utilities.c` | Validated input, dates, times and string comparison |
| `file_handler.c` | Save, load and memory cleanup |
| `reports.c` | Passenger and revenue report |
| `dashboard.c` | Summary statistics |

Generated files: `buses.txt`, `passengers.txt`, `bookings.txt`, `counters.txt`, `ticket_<ID>.txt` and `reservation_report.txt`.

## 6. Instructions to compile and execute

### Windows (GCC / MSYS2 UCRT64)

1. Extract the project ZIP and keep all source files together.
2. Install GCC in MSYS2 UCRT64 using `pacman -S mingw-w64-ucrt-x86_64-gcc`.
3. Add `C:\msys64\ucrt64\bin` to Windows PATH and reopen the terminal.
4. Open Command Prompt in the extracted folder and verify `gcc --version`.
5. Double-click `run_windows.bat`, or compile manually:

```bat
gcc -std=c11 -Wall -Wextra -O2 main.c bus.c reservation.c utilities.c file_handler.c reports.c dashboard.c -o red_force_bus.exe
red_force_bus.exe
```

In PowerShell, launch with `.\red_force_bus.exe`.

### Linux/macOS

Run `sh run_linux_mac.sh` in the project folder, or use:

```sh
cc -std=c11 -Wall -Wextra -O2 main.c bus.c reservation.c utilities.c file_handler.c reports.c dashboard.c -o red_force_bus
./red_force_bus
```

### Demonstration data

Add bus ID 101, bus number 101, route 10, Dehradun to Delhi, date 2026-12-10, departure 08:30, arrival 14:30, capacity 4, fare Rs 550. Choose option 5 to book seats 1 and 2. Enter Demo Passenger, age 18, gender M and contact 9876543210. Confirm with 1. Use the generated booking ID in options 6 and 7.

## 7. Sample test cases: expected and actual outputs

The existing project source was compiled with GCC using C11, `-Wall -Wextra -O2`, and executed in a clean Linux test directory. The following actual outputs are excerpts from the terminal runs. The tests use the four-seat demonstration bus above; IDs may differ when existing data is present.

| ID | Input / scenario | Expected output | Actual output | Result |
|---|---|---|---|---|
| T01 | Menu 99 | Reject invalid choice | Enter a whole number from 0 to 14. | Pass |
| T02 | Display routes before adding bus | Empty list message | No buses registered. Add a bus first. | Pass |
| T03 | Add bus 101 again | Reject duplicate ID | Bus ID already exists. | Pass |
| T04 | Search X to Y | No match | No matching buses found. | Pass |
| T05 | Request 5 seats on 4-seat bus | Reject overbooking | Insufficient seats. Booking rejected. | Pass |
| T06 | Select seat 1 twice | Reject duplicate selection | Seat occupied or already selected. Try another. | Pass |
| T07 | Enter age 0 | Request valid age | Enter a whole number from 1 to 120. | Pass |
| T08 | Enter contact abc | Reject invalid contact | Invalid contact. | Pass |
| T09 | Confirm seats 1 and 2 | ID 1001; fare Rs 1100 | BOOKING SUCCESSFUL. Unique Booking ID: 1001; Total fare : Rs 1100.00 | Pass |
| T10 | Check seats after booking | 2 booked, 2 free | Bus 101 \| Total 4 \| Booked 2 \| Available 2 | Pass |
| T11 | Attempt to book occupied seat 1 | Reject occupied seat | Seat occupied or already selected. Try another. | Pass |
| T12 | Decline new booking | No new reservation | Booking abandoned. | Pass |
| T13 | Display ticket 1001 | Export ticket file | Exported ticket_1001.txt | Pass |
| T14 | Generate report | Active 1, cancelled 0, Rs 1100 | Report saved: reservation_report.txt \| Active 1 \| Cancelled 0 \| Rs 1100.00 | Pass |
| T15 | Dashboard before cancellation | 50% occupancy; Rs 1100 | Seat occupancy : 50.0%; Active booking revenue : Rs 1100.00 | Pass |
| T16 | Restart program | Reload saved records | Loaded 1 buses, 1 passengers and 1 bookings. | Pass |
| T17 | Cancel booking 1001 | Release both seats | Booking cancelled. All seats released. No real payment/refund processed. | Pass |
| T18 | Cancel 1001 again | Reject repeat cancellation | Already cancelled. No seats changed. | Pass |
| T19 | Check seats after cancellation | 0 booked, 4 free | Bus 101 \| Total 4 \| Booked 0 \| Available 4 | Pass |
| T20 | Dashboard after cancellation | Zero occupancy and active revenue | Seat occupancy : 0.0%; Active booking revenue : Rs 0.00 | Pass |
| T21 | Restart and list bookings | Cancelled booking retained | Booking 1001 \| Demo Passenger \| Bus ID 101 \| 2 seats \| Rs 1100.00 \| CANCELLED | Pass |

### Limitations

This is an offline, single-instance educational application. Revenue represents active booking value, not collected payments. Each booking has one passenger record and up to 20 seats. Back up all four data files together; interrupted saves can leave inconsistent files. Windows execution, forced memory failures and every file-error scenario were not independently tested in this run.
