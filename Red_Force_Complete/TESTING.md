# RED FORCE - Testing and Demonstration

## Verified automated terminal scenarios
1. Added a bus with four seats and fare Rs 550.
2. Booked seats 1 and 2 under booking ID 1001 for one passenger.
3. Dashboard reported 2 reserved seats and 2 available seats.
4. Restarted program and loaded all three record categories.
5. Cancelled booking 1001 and dashboard reported 0 reserved and 4 available seats.
6. Restarted again and verified cancelled booking persisted.

## Suggested live viva test cases
- Enter invalid menu choice (e.g., 99): program rejects it.
- Add an existing Bus ID: duplicate rejected.
- Search a route that does not exist: appropriate message.
- Book more seats than free: rejected.
- Book a seat already reserved: rejected and request another seat.
- Select same seat twice in one booking: rejected.
- Enter invalid passenger age/contact: validation repeats.
- Cancel a booking twice: second cancellation refused.
- Export ticket by booking ID: `ticket_<ID>.txt` generated.
- Generate report and view dashboard before/after cancellation.
- Restart application to confirm data persistence.

## Responsibility breakdown from submitted documentation
- Trishil Chauhan: bus management, search, seat availability.
- Rudra Pratap: passenger registration, ticket booking, fare calculation, unique IDs.
- Arvind: cancellation, seat updates, files, integration, testing.

## Data backup
Copy `buses.txt`, `passengers.txt`, `bookings.txt`, and `counters.txt` together. Do not manually edit these files during a demo.
