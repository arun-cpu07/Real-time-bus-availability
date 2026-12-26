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
  return 0;
}
