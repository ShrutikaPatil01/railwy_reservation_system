#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- STRUCTURES ---------- */

struct User {
    char username[30];
    char password[30];
};

struct Train {
    int train_no;
    char name[50];
    char source[30];
    char destination[30];
    int total_seats;
    int available_seats;
};

struct Ticket {
    char pnr[20];
    char username[30];
    int train_no;
    int seat_no;
    char status[15]; // CONFIRMED
};

/* ---------- FUNCTION DECLARATIONS ---------- */

void registerUser();
int loginUser(char username[]);
void userMenu(char username[]);
void adminMenu();

void addTrain();
void viewTrains();

void bookTicket(char username[]);
void cancelTicket(char username[]);
void viewBookings(char username[]);

void generatePNR(char pnr[]);

/* ---------- MAIN ---------- */

int main()
{
    int choice;
    char username[30];

    while (1)
    {
        printf("\n===== RAILWAY RESERVATION SYSTEM =====\n");
        printf("1. User Registration\n");
        printf("2. User Login\n");
        printf("3. Admin Login\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            registerUser();
            break;

        case 2:
            if (loginUser(username))
                userMenu(username);
            else
                printf("Invalid login!\n");
            break;

        case 3:
            adminMenu();
            break;

        case 4:
            printf("Thank you for using Railway System\n");
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }
}

/* ---------- USER REGISTRATION ---------- */

void registerUser()
{
    FILE *fp;
    struct User u;

    fp = fopen("users.dat", "ab");
    if (!fp) {
        printf("File error\n");
        return;
    }

    printf("Enter username: ");
    scanf("%s", u.username);
    printf("Enter password: ");
    scanf("%s", u.password);

    fwrite(&u, sizeof(u), 1, fp);
    fclose(fp);

    printf("Registration successful!\n");
}

/* ---------- USER LOGIN ---------- */

int loginUser(char username[])
{
    FILE *fp;
    struct User u;
    char pass[30];

    fp = fopen("users.dat", "rb");
    if (!fp) return 0;

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", pass);

    while (fread(&u, sizeof(u), 1, fp))
    {
        if (strcmp(u.username, username) == 0 &&
            strcmp(u.password, pass) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* ---------- ADMIN MENU ---------- */

void adminMenu()
{
    int ch;
    while (1)
    {
        printf("\n--- ADMIN MENU ---\n");
        printf("1. Add Train\n");
        printf("2. View Trains\n");
        printf("3. Back\n");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1: addTrain(); break;
        case 2: viewTrains(); break;
        case 3: return;
        default: printf("Invalid\n");
        }
    }
}

/* ---------- ADD TRAIN ---------- */

void addTrain()
{
    FILE *fp;
    struct Train t;

    fp = fopen("trains.dat", "ab");
    if (!fp) {
        printf("File error\n");
        return;
    }

    printf("Train No: ");
    scanf("%d", &t.train_no);
    printf("Train Name: ");
    scanf("%s", t.name);
    printf("Source: ");
    scanf("%s", t.source);
    printf("Destination: ");
    scanf("%s", t.destination);
    printf("Total Seats: ");
    scanf("%d", &t.total_seats);

    t.available_seats = t.total_seats;

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);

    printf("Train added successfully\n");
}

/* ---------- VIEW TRAINS ---------- */

void viewTrains()
{
    FILE *fp;
    struct Train t;

    fp = fopen("trains.dat", "rb");
    if (!fp) {
        printf("No trains available\n");
        return;
    }

    printf("\nTrainNo  Name  From  To  Seats\n");
    while (fread(&t, sizeof(t), 1, fp))
    {
        printf("%d  %s  %s  %s  %d\n",
               t.train_no, t.name, t.source,
               t.destination, t.available_seats);
    }

    fclose(fp);
}

/* ---------- USER MENU ---------- */

void userMenu(char username[])
{
    int ch;
    while (1)
    {
        printf("\n--- USER MENU (%s) ---\n", username);
        printf("1. View Trains\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. View My Bookings\n");
        printf("5. Logout\n");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1: viewTrains(); break;
        case 2: bookTicket(username); break;
        case 3: cancelTicket(username); break;
        case 4: viewBookings(username); break;
        case 5: return;
        default: printf("Invalid\n");
        }
    }
}

/* ---------- PNR GENERATION ---------- */

void generatePNR(char pnr[])
{
    time_t t;
    time(&t);
    sprintf(pnr, "PNR%ld", t);
}

/* ---------- BOOK TICKET ---------- */

void bookTicket(char username[])
{
    FILE *fp, *temp;
    struct Train t;
    struct Ticket ticket;
    int train_no, found = 0;

    viewTrains();
    printf("Enter Train No: ");
    scanf("%d", &train_no);

    fp = fopen("trains.dat", "rb");
    temp = fopen("temp.dat", "wb");

    while (fread(&t, sizeof(t), 1, fp))
    {
        if (t.train_no == train_no && t.available_seats > 0)
        {
            found = 1;
            t.available_seats--;

            generatePNR(ticket.pnr);
            strcpy(ticket.username, username);
            ticket.train_no = train_no;
            ticket.seat_no = t.total_seats - t.available_seats;
            strcpy(ticket.status, "CONFIRMED");

            FILE *tf = fopen("tickets.dat", "ab");
            fwrite(&ticket, sizeof(ticket), 1, tf);
            fclose(tf);

            printf("Ticket booked! PNR: %s Seat: %d\n",
                   ticket.pnr, ticket.seat_no);
        }
        fwrite(&t, sizeof(t), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("trains.dat");
    rename("temp.dat", "trains.dat");

    if (!found)
        printf("Train not found or no seats available\n");
}

/* ---------- CANCEL TICKET ---------- */

void cancelTicket(char username[])
{
    FILE *fp, *temp;
    struct Ticket t;
    char pnr[20];
    int found = 0;

    printf("Enter PNR to cancel: ");
    scanf("%s", pnr);

    fp = fopen("tickets.dat", "rb");
    temp = fopen("temp.dat", "wb");

    while (fread(&t, sizeof(t), 1, fp))
    {
        if (strcmp(t.pnr, pnr) == 0 &&
            strcmp(t.username, username) == 0)
        {
            found = 1;
            printf("Ticket cancelled successfully\n");
            continue;
        }
        fwrite(&t, sizeof(t), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("tickets.dat");
    rename("temp.dat", "tickets.dat");

    if (!found)
        printf("PNR not found\n");
}

/* ---------- VIEW BOOKINGS ---------- */

void viewBookings(char username[])
{
    FILE *fp;
    struct Ticket t;
    int found = 0;

    fp = fopen("tickets.dat", "rb");
    if (!fp) {
        printf("No bookings\n");
        return;
    }

    while (fread(&t, sizeof(t), 1, fp))
    {
        if (strcmp(t.username, username) == 0)
        {
            printf("PNR: %s Train: %d Seat: %d Status: %s\n",
                   t.pnr, t.train_no, t.seat_no, t.status);
            found = 1;
        }
    }

    fclose(fp);

    if (!found)
        printf("No bookings found\n");
}
