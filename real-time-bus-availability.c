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