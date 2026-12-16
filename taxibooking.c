#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BASE_FARE 100
#define EXTRA_FARE 10
#define DISTANCE_BETWEEN_POINTS 15
#define TIME_BETWEEN_POINTS 1

typedef struct {
    int taxiID;
    int totalEarnings;
    int lastDropTime;
    char lastDropPoint;
} Taxi;

typedef struct {
    int bookingID;
    int customerID;
    int taxiID;
    char pickupPoint;
    char dropPoint;
    int pickupTime;
    int dropTime;
    int amount;
} Booking;

Taxi *taxis = NULL;
Booking *bookings = NULL;

int totalTaxis = 0;
int bookingCount = 0;

// Read an integer safely
int readInt(const char *message) {
    char input[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error.\n");
            exit(1);
        }

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end != input && *end == '\0' && value >= 0 && value <= 2147483647L) {
            return (int)value;
        }

        printf("Invalid input! Please enter a valid non-negative number.\n");
    }
}

// Read a location between A and F
char readPoint(const char *message) {
    char input[100];

    while (1) {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error.\n");
            exit(1);
        }

        if (input[0] != '\0' &&
            input[1] == '\n' &&
            toupper((unsigned char)input[0]) >= 'A' &&
            toupper((unsigned char)input[0]) <= 'F') {
            return (char)toupper((unsigned char)input[0]);
        }

        printf("Invalid point! Enter a location from A to F.\n");
    }
}

// Calculate distance
int calculateDistance(char point1, char point2) {
    int difference = abs(point2 - point1);
    return difference * DISTANCE_BETWEEN_POINTS;
}

// Calculate fare
int calculateFare(char pickupPoint, char dropPoint) {
    int distance = calculateDistance(pickupPoint, dropPoint);

    if (distance <= 5) {
        return BASE_FARE;
    }

    return BASE_FARE + (distance - 5) * EXTRA_FARE;
}

// Calculate drop time
int calculateDropTime(char pickupPoint, char dropPoint, int pickupTime) {
    int travelTime = abs(dropPoint - pickupPoint) * TIME_BETWEEN_POINTS;
    return pickupTime + travelTime;
}

// Initialize a new taxi
int addTaxi() {
    Taxi *temp = realloc(taxis, (totalTaxis + 1) * sizeof(Taxi));

    if (temp == NULL) {
        printf("Unable to add taxi. Memory allocation failed.\n");
        return 0;
    }

    taxis = temp;

    totalTaxis++;

    taxis[totalTaxis - 1].taxiID = totalTaxis;
    taxis[totalTaxis - 1].totalEarnings = 0;
    taxis[totalTaxis - 1].lastDropTime = 0;
    taxis[totalTaxis - 1].lastDropPoint = 'A';

    printf("Taxi-%d has been added successfully.\n", totalTaxis);

    return 1;
}

// Find the nearest available taxi
int findAvailableTaxi(char pickupPoint, int pickupTime) {
    int selectedTaxi = -1;
    int minimumDistance = 2147483647;
    int minimumEarnings = 2147483647;

    for (int i = 0; i < totalTaxis; i++) {

        int distance = calculateDistance(
            taxis[i].lastDropPoint,
            pickupPoint
        );

        int arrivalTime = taxis[i].lastDropTime +
                          abs(taxis[i].lastDropPoint - pickupPoint)
                          * TIME_BETWEEN_POINTS;

        // Check whether taxi can reach pickup point on time
        if (arrivalTime <= pickupTime) {

            if (distance < minimumDistance ||
                (distance == minimumDistance &&
                 taxis[i].totalEarnings < minimumEarnings)) {

                selectedTaxi = i;
                minimumDistance = distance;
                minimumEarnings = taxis[i].totalEarnings;
            }
        }
    }

    return selectedTaxi;
}

// Book a taxi
void bookTaxi(int customerID, char pickupPoint,
              char dropPoint, int pickupTime) {

    int taxiIndex = findAvailableTaxi(pickupPoint, pickupTime);

    if (taxiIndex == -1) {
        printf("\nBooking rejected! No taxi is available at that time.\n");
        return;
    }

    int fare = calculateFare(pickupPoint, dropPoint);

    int dropTime = calculateDropTime(
        pickupPoint,
        dropPoint,
        pickupTime
    );

    Booking *temp = realloc(
        bookings,
        (bookingCount + 1) * sizeof(Booking)
    );

    if (temp == NULL) {
        printf("Booking failed. Memory allocation error.\n");
        return;
    }

    bookings = temp;

    Booking newBooking;

    newBooking.bookingID = bookingCount + 1;
    newBooking.customerID = customerID;
    newBooking.taxiID = taxis[taxiIndex].taxiID;
    newBooking.pickupPoint = pickupPoint;
    newBooking.dropPoint = dropPoint;
    newBooking.pickupTime = pickupTime;
    newBooking.dropTime = dropTime;
    newBooking.amount = fare;

    bookings[bookingCount] = newBooking;
    bookingCount++;

    taxis[taxiIndex].totalEarnings += fare;
    taxis[taxiIndex].lastDropTime = dropTime;
    taxis[taxiIndex].lastDropPoint = dropPoint;

    printf("\nTaxi can be allotted.\n");
    printf("Taxi-%d is allotted.\n", taxis[taxiIndex].taxiID);
    printf("Booking ID: %d\n", newBooking.bookingID);
    printf("Fare: Rs. %d\n", fare);
    printf("Drop Time: %d\n", dropTime);
}

// Display all taxi details
void displayTaxiDetails() {

    if (totalTaxis == 0) {
        printf("\nNo taxis available.\n");
        return;
    }

    printf("\n========== TAXI DETAILS ==========\n");

    for (int i = 0; i < totalTaxis; i++) {

        printf("\nTaxi-%d Total Earnings: Rs. %d\n",
               taxis[i].taxiID,
               taxis[i].totalEarnings);

        printf("BookingID CustomerID From To PickupTime DropTime Amount\n");

        int found = 0;

        for (int j = 0; j < bookingCount; j++) {

            if (bookings[j].taxiID == taxis[i].taxiID) {

                printf("%-10d %-11d %-4c %-4c %-10d %-8d Rs.%d\n",
                       bookings[j].bookingID,
                       bookings[j].customerID,
                       bookings[j].pickupPoint,
                       bookings[j].dropPoint,
                       bookings[j].pickupTime,
                       bookings[j].dropTime,
                       bookings[j].amount);

                found = 1;
            }
        }

        if (!found) {
            printf("No bookings yet.\n");
        }
    }

    printf("\n==================================\n");
}

// Main function
int main() {

    // Initialize four taxis
    for (int i = 0; i < 4; i++) {
        if (!addTaxi()) {
            free(taxis);
            return 1;
        }
    }

    int choice;

    do {

        printf("\n================================\n");
        printf("       CALL TAXI BOOKING SYSTEM\n");
        printf("================================\n");

        printf("1. Book Taxi for a Customer\n");
        printf("2. Display Taxi Details\n");
        printf("3. Add Taxi\n");
        printf("4. Exit\n");

        printf("================================\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {

            case 1: {
                int customerID, pickupTime;
                char pickupPoint, dropPoint;

                customerID = readInt("Enter Customer ID: ");

                pickupPoint = readPoint("Enter Pickup Point (A-F): ");
                dropPoint = readPoint("Enter Drop Point (A-F): ");

                if (pickupPoint == dropPoint) {
                    printf("Pickup and drop points must be different.\n");
                    break;
                }

                pickupTime = readInt("Enter Pickup Time (hours): ");

                bookTaxi(
                    customerID,
                    pickupPoint,
                    dropPoint,
                    pickupTime
                );

                break;
            }

            case 2:
                displayTaxiDetails();
                break;

            case 3:
                addTaxi();
                break;

            case 4:
                printf("\nExiting Call Taxi Booking System...\n");
                break;

            default:
                printf("Invalid choice! Please select 1 to 4.\n");
        }

    } while (choice != 4);

    free(taxis);
    free(bookings);

    return 0;
}