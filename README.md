# Online Payment System (C++ + SQLite)

This project is a simple console-based payment application developed in C++.
The system allows users to make payments and stores all transactions in a local SQLite database.

## Features
- Select payment method (Credit Card, PayPal, Crypto)
- Enter payment amount and user information
- Save transactions into a database
- View transaction history

## Technologies
- C++
- SQLite (sqlite3 command line tool)

## Project Files
- main.cpp : application source code
- payments.db : database file
- sqlite3.exe : sqlite tool used by the program

## How to Run (Windows)
Open PowerShell in the project folder.

Compile:
g++ main.cpp -o app.exe

Run:
.\app.exe

## Notes
Transactions remain saved after the program closes because they are stored in payments.db.