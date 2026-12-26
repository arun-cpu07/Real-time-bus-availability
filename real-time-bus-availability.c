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
