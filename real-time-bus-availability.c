#include <stdio.h>
#include <string.h>

struct bus {
    char name[20];
    int bus_id;
    int max_seats;
    int seat_booking_status[10];
    char passenger_name[10][30]; // Added to store passenger name for each of the 10 seats
};

void view_bus(struct bus b[]);
void view_bus_seats(struct bus b[], int n);
void book_tickets(struct bus b[], int n, int seat_n, int seat_id);
void cancel_tickets(struct bus b[], int n, int seat_n, int seat_id);
int calc_tot_fare(struct bus b[], int n);

int main() {
struct bus buses[5] = {
        {"Bus_1", 7, 10},
        {"Bus_2", 1, 10},
        {"Bus_3", 2, 10},
        {"Bus_4", 3, 10}
    };

    // Declare all variables at the top of main() to avoid switch-case errors
    int choice, idb, n, i;
    int seat_n, seat_id;

    while (1) {
        printf("\n\t\tReal time bus seat availability system for buses from CBE to Chennai:");
        printf("\n1.View buses\n2.View available bus seats\n3.Book a seat\n4.Cancel a seat\n5.Exit\n\tEnter your choice(1, 2, 3, 4, 5): ");
        scanf("%d", &choice);

        if (choice == 5) {
            break;
        }

        switch (choice) {
            case 1:
                view_bus(buses);
                break;

            case 2:
                view_bus(buses);
                printf("\nEnter the bus id to see available bus seats: ");
                scanf("%d", &idb);

                // Fixed search loop
                n = -1;
                for (i = 0; buses[i].bus_id != 0; i++) {
                    if (buses[i].bus_id == idb) {
                        n = i;
                        break;
                    }
                }

                if (n != -1) {
                    view_bus_seats(buses, n);
                } else {
                    printf("\nEnter a valid bus id\n");
                }
                break;

            case 3:
                view_bus(buses);
                printf("\nEnter the bus id to book bus seats: ");
                scanf("%d", &idb);

                n = -1;
                for (i = 0; buses[i].bus_id != 0; i++) {
                    if (buses[i].bus_id == idb) {
                        n = i;
                        break;
                    }
                }

                if (n != -1) {
                    view_bus_seats(buses, n);
                } else {
                    printf("\nEnter a valid bus id\n");
                    break;
                }

                printf("\nEnter the number of seats to book in %s: ", buses[n].name);
                scanf("%d", &seat_n);
                printf("Enter the starting seat number in %s: ", buses[n].name);
                scanf("%d", &seat_id);

                book_tickets(buses, n, seat_n, seat_id);
                break;

            case 4:
                view_bus(buses);
                printf("\nEnter the bus id to cancel bus seats: ");
                scanf("%d", &idb);

                n = -1;
                for (i = 0; buses[i].bus_id != 0; i++) {
                    if (buses[i].bus_id == idb) {
                        n = i;
                        break;
                    }
                }

                if (n != -1) {
                    view_bus_seats(buses, n);
                } else {
                    printf("\nEnter a valid bus id\n");
                    break;
                }

                printf("\nEnter the number of seats to cancel in %s: ", buses[n].name);
                scanf("%d", &seat_n);
                printf("\nEnter the seat id to cancel in %s: ", buses[n].name);
                scanf("%d", &seat_id);

                cancel_tickets(buses, n, seat_n, seat_id);
                break;

            default:
                printf("\n\tInvalid choice:(\n");
                break;
        }
    }

  return 0;
}
int calc_tot_fare(struct bus b[], int n) {
    int rate = 0;
    int id = b[n].bus_id;
    switch (id) {
        case 1:
            rate = 2 * 10;
            break;
        case 2:
            rate = 3 * 11;
            break;
        case 3:
            rate = 2 * 15;
            break;
        case 7:
            rate = 1 * 20;
            break;
    }
    return rate;
}

void view_bus(struct bus b[]) {
    int i;
    printf("\n%-20s|  %-10s", "Bus name", "Bus ID");
    for (i = 0; b[i].bus_id != 0; i++) {
        printf("\n%-20s|  %-10d", b[i].name, b[i].bus_id);
    }
    printf("\n");
}

void view_bus_seats(struct bus b[], int n) {
    int i;
    for (i = 0; i < 10; i++) {
        if (b[n].seat_booking_status[i] == 0) {
            printf("Seat number: %2d  Available\n", i + 1);
        } else {
            printf("Seat number: %2d  Booked (Passenger: %s)\n", i + 1, b[n].passenger_name[i]);
        }
    }
}
void book_tickets(struct bus b[], int n, int seat_n, int seat_id) {
    int j, k;
    char clear_buf[5];

    // Check if seat numbers are valid (between 1 and 10)
    if (seat_id < 1 || (seat_id - 1 + seat_n) > 10) {
        printf("\nInvalid seat range! Bus only has seats 1 to 10.\n");
        return;
    }

    // First check if ALL requested seats are free before booking any
    for (j = seat_id - 1, k = 0; k < seat_n; k++, j++) {
        if (b[n].seat_booking_status[j] == 1) {
            printf("\nSeat %d is already booked :( Booking cancelled.\n", j + 1);
            return;
        }
    }

    gets(clear_buf); // Clear newline left by scanf before using gets()

    // Book the seats and ask passenger names
    for (j = seat_id - 1, k = 0; k < seat_n; k++, j++) {
        printf("Enter passenger name for Seat %d: ", j + 1);
        gets(b[n].passenger_name[j]);
        b[n].seat_booking_status[j] = 1;
    }

    printf("\n--- Booking Confirmed ---");
    printf("\nNumber of seats booked: %d", seat_n);
    printf("\nTotal fare: Rs. %d\n", calc_tot_fare(b, n) * seat_n);
}

void cancel_tickets(struct bus b[], int n, int seat_n, int seat_id) {
    int j, k;

    if (seat_id < 1 || (seat_id - 1 + seat_n) > 10) {
        printf("\nInvalid seat range! Bus only has seats 1 to 10.\n");
        return;
    }

    for (j = seat_id - 1, k = 0; k < seat_n; k++, j++) {
        if (b[n].seat_booking_status[j] == 0) {
            printf("\nSeat %d is already empty... Try booking it :)\n", j + 1);
        } else {
            b[n].seat_booking_status[j] = 0;
            strcpy(b[n].passenger_name[j], "");
            printf("\nSeat %d cancelled successfully!\n", j + 1);
        }
    }
}

