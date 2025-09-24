#include <stdio.h>
#include <string.h>

// ---------------- Structures ----------------
typedef struct {
    int hours;
    int minutes;
    int seconds;
} TIME;

typedef struct {
    char flightNumber[10];
    char airline[50];
    char departure[50];
    char arrival[50];
    TIME departureTime;
    TIME arrivalTime;
} FLIGHT;

// ---------------- Utility function ----------------
int compareTime(TIME t1, TIME t2) {
    if (t1.hours != t2.hours) return t1.hours - t2.hours;
    if (t1.minutes != t2.minutes) return t1.minutes - t2.minutes;
    return t1.seconds - t2.seconds;
}

// ---------------- Functions ----------------
void EnterFlights(FLIGHT flights[], int N) {
    for (int i = 0; i < N; i++) {
        printf("\n=== Enter details for flight %d ===\n", i + 1);

        printf("Flight number: ");
        scanf("%s", flights[i].flightNumber);

        printf("Airline: ");
        scanf("%s", flights[i].airline);

        printf("Departure airport: ");
        scanf("%s", flights[i].departure);

        printf("Arrival airport: ");
        scanf("%s", flights[i].arrival);

        printf("Departure time (hh mm ss): ");
        scanf("%d %d %d", &flights[i].departureTime.hours, &flights[i].departureTime.minutes,
                         &flights[i].departureTime.seconds);

        printf("Arrival time (hh mm ss): ");
        scanf("%d %d %d", &flights[i].arrivalTime.hours, &flights[i].arrivalTime.minutes,
                         &flights[i].arrivalTime.seconds);
    }
}

void ShowFlights(FLIGHT flights[], int N, char *A1, char *A2, TIME start, TIME end) {
    printf("\nFlights from %s to %s between %02d:%02d:%02d and %02d:%02d:%02d:\n",
           A1, A2, start.hours, start.minutes, start.seconds,
           end.hours, end.minutes, end.seconds);

    int found = 0;
    for (int i = 0; i < N; i++) {
        if (strcmp(flights[i].departure, A1) == 0 &&
            strcmp(flights[i].arrival, A2) == 0 &&
            compareTime(flights[i].departureTime, start) >= 0 &&
            compareTime(flights[i].departureTime, end) <= 0) {
            printf(" - Flight %s\n", flights[i].flightNumber);
            found = 1;
        }
    }
    if (!found) {
        printf("No flights found.\n");
    }
}

void ShowArrivalTime(FLIGHT flights[], int N, char *flightNumber) {
    for (int i = 0; i < N; i++) {
        if (strcmp(flights[i].flightNumber, flightNumber) == 0) {
            printf("Arrival time of flight %s: %02d:%02d:%02d\n", flightNumber,
                   flights[i].arrivalTime.hours, flights[i].arrivalTime.minutes,
                   flights[i].arrivalTime.seconds);
            return;
        }
    }
    printf("Flight %s not found.\n", flightNumber);
}

// ---------------- Main program ----------------
int main() {
    FLIGHT flights[10];

    // 1. Read 10 flights
    EnterFlights(flights, 10);

    // 2. Show flights from airport A1 → A2 between two times
    TIME start = {12, 15, 0}; // 12:15:00
    TIME end   = {15, 20, 0}; // 15:20:00
    ShowFlights(flights, 10, "Nabeul", "Tunis", start, end);

    // 3. Show arrival time of a specific flight
    ShowArrivalTime(flights, 10, "5150");

    return 0;
}

