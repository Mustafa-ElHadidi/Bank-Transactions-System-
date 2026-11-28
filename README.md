# Bank Transactions System (C++ Console)

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![Storage](https://img.shields.io/badge/storage-text%20file-informational)

A console application written in C++ to manage bank clients and their transactions. On top of the usual client operations (show, add, delete, update, find), it adds a **Transactions menu** for deposits, withdrawals and the total of all balances. All data is saved in a text file, so nothing is lost when the program closes.

The project comes in two versions of the same system. Version 1 is the first working solution, and Version 2 is a rewrite with a cleaner structure. See [Version 1 vs Version 2](#version-1-vs-version-2).

## Table of Contents

- [Features](#features)
- [Screenshots](#screenshots)
- [Project structure](#project-structure)
- [Version 1 vs Version 2](#version-1-vs-version-2)
- [Data file format](#data-file-format)
- [How to run](#how-to-run)
- [What I practiced](#what-i-practiced)
- [Limitations](#limitations)

## Features

**Main menu**

1. **Show client list**: all clients in a formatted table.
2. **Add new client**: the account number must be unique, and you can keep adding clients one after another.
3. **Delete client**: shows the client card and asks for confirmation first.
4. **Update client info**: shows the client card, asks for confirmation, then takes the new data.
5. **Find client**: search by account number and show the client card.
6. **Transactions**: opens the transactions menu.
7. **Exit**.

**Transactions menu**

1. **Deposit**: adds an amount to a client's balance and shows the new balance.
2. **Withdraw**: subtracts an amount from a client's balance. If the amount is bigger than the balance, the program tells you the maximum you can withdraw and asks again.
3. **Total balances**: lists every client with their balance and the total of all balances.
4. **Back to the main menu**.

Deposits and withdrawals ask for confirmation before they are saved.

## Screenshots

### Main Menu
![Main Menu](Screenshots/01_MainMenu.png)

### Show Client List
![Show Client List](Screenshots/02_ShowClients.png)

### Add New Client
![Add New Client](Screenshots/03_AddClient.png)

### Delete Client
![Delete Client](Screenshots/04_DeleteClient.png)

### Update Client Info
![Update Client](Screenshots/05_UpdateClient.png)

### Find Client
![Find Client](Screenshots/06_FindClient.png)

### Transactions Menu
![Transactions Menu](Screenshots/07_TransactionsMenu.png)

### Deposit
![Deposit](Screenshots/08_Deposit.png)

### Withdraw
![Withdraw](Screenshots/09_Withdraw.png)

### Total Balances
![Total Balances](Screenshots/10_TotalBalances.png)

### Exit
![Exit](Screenshots/11_End.png)

## Project structure

```
.
├── Version1/
│   ├── main.cpp
│   └── Clients.txt
├── Version2/
│   ├── main.cpp
│   └── Clients.txt
├── Screenshots/
├── README.md
└── .gitignore
```

## Version 1 vs Version 2

Both versions have the same features. The difference is in how the code is organized.

| | Version 1 | Version 2 |
|---|---|---|
| Main menu | a loop in `Start()` with a `switch` on a plain number | an `enum` for the menu options, and a separate screen function for each operation |
| Clients while running | loaded once into a `vector`, and the whole file is rewritten after each change | the file is read again in every screen, and new clients are appended to the file |
| Add client | asks for the account number, and goes back to the menu if it already exists | asks again until the account number is unique, and offers "add more clients?" |
| Withdraw more than the balance | shows an error and cancels the operation | shows the maximum allowed and asks for another amount |
| After a transaction | goes back to the main menu | goes back to the transactions menu |
| Deposit and withdraw code | a separate function for each | one function, and withdraw sends a negative amount |
| Empty file | shows an empty table | shows "No Clients Available In the System!" |
| Naming style | `Save_To_Vector`, `Add_New_client` | `LoadCleintsDataFromFile`, `AddNewClient` |

## Data file format

Each client is one line in `Clients.txt`, with fields separated by `#//#`:

```
AccountNumber#//#PinCode#//#Name#//#Phone#//#AccountBalance
```

Sample data (fake):

```
A101#//#1234#//#Mohammed Abu-Hadhoud#//#0799997886#//#5000.000000
A102#//#1234#//#Khalil Ahmed#//#8928982#//#8748.000000
A103#//#1234#//#Adli Haddad#//#8983883#//#555.000000
```

The program reads the file from the folder it runs in, so run each version from inside its own folder.

## How to run

Requires a C++ compiler such as g++ (MinGW) or the one that comes with Visual Studio Code.

```bash
cd Version2
g++ -std=c++17 main.cpp -o bank
./bank          # on Windows PowerShell: .\bank.exe
```

If `Clients.txt` does not exist, the program creates it the first time you add a client.

## What I practiced

- `struct` and `vector` to hold records in memory
- Reading and writing text files with `fstream`
- Splitting a line into fields and joining fields back into a line
- The mark-for-delete technique: mark the record, then rewrite the file without it
- Updating a record and saving the whole file again (deposit and withdraw)
- Validating input with loops, for example a withdrawal that is bigger than the balance
- Using `enum` to make two menus readable
- Breaking a program into small functions and screens

## Limitations

- Works on **Windows only**, because it uses `system("cls")` and `system("pause")`.
- Data is saved in a plain text file, including PIN codes. This project is for learning, not for real banking data.
- Input validation is basic.
