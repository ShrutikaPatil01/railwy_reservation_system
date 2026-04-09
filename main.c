#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
struct User {
    char username[30];
    char password[30];
};
struct Train {
    int train_no;//Unique train ID              
    char name[50];//Train name
    char source[30];//Starting station
    char destination[30];//ending station
    int total_seats;//total seats in train
    int available_seats;//available seats in train
};
struct Ticket {
    char pnr[20];//passenger name record(a unique ticket id)
    char username[30];
    int train_no;//tell to which train the ticket belong to
    int seat_no;
    char status[15]; // CONFIRMED or waiting
};
void registerUser();//register a new user into the system(Takes username & password Stores them in users.dat)
int loginUser(char username[]);//if login succesful return 1 else return 0
void userMenu(char username[]);//Displays menu after user logs in.
void adminMenu();//Displays menu after user logs in

void addTrain();
void viewTrains();

void bookTicket(char username[]);
void cancelTicket(char username[]);
void viewBookings(char username[]);

void generatePNR(char pnr[]);//declaration of all the functions used
