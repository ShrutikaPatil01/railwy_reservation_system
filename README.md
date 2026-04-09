# railwy_reservation_system
Console-based Railway Reservation System in C featuring user authentication, train management, ticket booking, cancellation, and file-based data storage.
##Detailed Project Overview

The **Railway Reservation System** is a console-based application developed using the C programming language to simulate the core functionalities of a real-world railway ticket booking system. The system is designed with two main modules: **User Module** and **Admin Module**, allowing efficient management of train records and passenger reservations.

The primary objective of this project is to demonstrate the practical implementation of **file handling, structures, modular programming, and data persistence** in C. The application stores all information, including user credentials, train details, and ticket records, in **binary files**, ensuring that data remains available even after the program is closed.

In this system, users can register themselves by creating a username and password. Once registered, users can securely log in and access various services such as viewing available trains, booking tickets, canceling reservations, and checking their booking history. During ticket booking, the system verifies seat availability, assigns a seat number, and generates a **unique PNR (Passenger Name Record)** using the system time. Each booking is stored permanently in a ticket database file.

The admin module provides functionality to manage train information. Administrators can add new train records by entering train number, train name, source, destination, and total seat capacity. The system automatically tracks available seats and updates them whenever a ticket is booked.

When a ticket is canceled, the system removes the corresponding booking record and updates the data files accordingly. The use of temporary files ensures safe modification of stored data without corruption.

Overall, this project demonstrates how a structured and modular approach can be used to build a **real-time simulation system** using core C programming concepts. It serves as an educational project for understanding **file-based data management, record handling, and system-level application design** in C.
