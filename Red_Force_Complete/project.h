#ifndef PROJECT_H
#define PROJECT_H
#include <stddef.h>
typedef struct {int id,number,route;char source[40],destination[40],date[16],departure[8],arrival[8];int capacity;double fare;} Bus;
typedef enum {CANCELLED=0,ACTIVE=1} BookingStatus;
typedef struct {int id,age;char name[50],gender,contact[20];} Passenger;
typedef struct {int id,busId,passengerId,count;int *seats;double total;BookingStatus status;} Booking;
extern Bus *buses;extern Passenger *passengers;extern Booking *bookings;
extern size_t busCount,passengerCount,bookingCount;
extern int nextBooking,nextPassenger;
int readInt(const char *,int,int);double readFare(const char *);void readText(const char *,char *,size_t);int dateValid(const char *);int timeValid(const char *);int same(const char *,const char *);void line(void);
int busIndex(int);int bookingIndex(int);int passengerIndex(int);int occupied(int,int);int seatsLeft(int);void addBus(void);void modifyBus(void);void listBuses(void);void searchBuses(void);void showSeats(void);
void reserve(void);void cancelBooking(void);void showBookings(void);void findBooking(void);void ticket(void);void printBooking(const Booking *,int);void dashboard(void);void report(void);
int saveAll(void);int loadAll(void);void freeAll(void);
#endif
