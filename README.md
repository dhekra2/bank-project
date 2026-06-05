# 🏦 Bank Management System

A console-based bank management system written in **C++** that allows bank staff to manage client accounts and perform financial transactions. Client data is persisted to a text file, making it simple to set up with no database required.

---

## Features

### Client Management
- **List Clients** — Display all registered clients in a formatted table
- **Add Client** — Register one or more new clients with account details
- **Delete Client** — Remove a client record after confirmation
- **Update Client** — Edit an existing client's information
- **Find Client** — Look up a client by account number

### Transactions
- **Deposit** — Add funds to a client's account balance
- **Withdraw** — Deduct funds with a balance-check guard (prevents overdraft)
- **Total Balances** — View all accounts with a grand total of all balances

---

## Project Structure

```
bank-project/
├── bank-project.cpp          # Main source file (all logic)
├── bank-project.sln          # Visual Studio solution file
├── bank-project.vcxproj      # Visual Studio project file
├── bank-project.vcxproj.filters
├── bank-project.vcxproj.user
├── Clients.txt               # Flat-file database (auto-created)
└── x64/Debug/                # Compiled output directory
```

---

## Data Storage

Client records are stored in `Clients.txt` using a `#//#` delimiter:

```
A100#//#1234#//#John Smith#//#0501234567#//#5000.000000
A101#//#5678#//#Jane Doe#//#0557654321#//#12500.000000
```

Each record contains:

| Field | Description |
|---|---|
| Account Number | Unique client identifier |
| Pin Code | Client's PIN |
| Name | Full name |
| Phone | Phone number |
| Balance | Account balance (double) |

---

## Getting Started

### Prerequisites

- Windows OS
- [Visual Studio](https://visualstudio.microsoft.com/) (2019 or later recommended) with the **Desktop development with C++** workload

### Build & Run

1. Clone the repository:
   ```bash
   git clone https://github.com/dhekra2/bank-project.git
   ```

2. Open `bank-project.sln` in Visual Studio.

3. Build the solution: **Build → Build Solution** (`Ctrl + Shift + B`).

4. Run the application: **Debug → Start Without Debugging** (`Ctrl + F5`).

> The compiled executable will be placed in `x64/Debug/`.

---

## Usage

On launch, the **Main Menu** is displayed:

```
===================================
         Main Menu Screen
===================================
 [1] Show Client List.
 [2] Add new Client.
 [3] Delete Client.
 [4] Update Client.
 [5] Find Client.
 [6] Transactions.
 [7] Exit.
===================================
```

Selecting **[6] Transactions** opens the Transactions sub-menu:

```
===================================
     Transactions Menu Screen
===================================
 [1] Deposit.
 [2] Withdraw.
 [3] TotalBalances.
 [4] MainMenu.
===================================
```

---

## Tech Stack

| Technology | Details |
|---|---|
| Language | C++ (Standard Library) |
| IDE | Visual Studio (MSVC) |
| Architecture | x64 |
| Storage | Flat file (`Clients.txt`) |

**Key libraries used:** `<iostream>`, `<fstream>`, `<string>`, `<vector>`, `<iomanip>`

---

## Limitations & Notes

- This is a **console application** — no GUI.
- **No authentication** is enforced at login; the system is intended for internal staff use.
- The application uses `system("cls")` and `system("pause")`, which are Windows-specific.
- Data is stored in plain text; it is not suitable for production use without encryption.

---

## License

This project is open source and available for educational purposes.

## Course source : 
https://programmingadvices.com/
