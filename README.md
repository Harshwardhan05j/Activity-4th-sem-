# Bank Management System (SQLite)

A simple C++ console-based bank management system that uses **SQLite3** as its backend database via the `sqlite3.exe` CLI tool.

## Features

- Create bank accounts
- Deposit & withdraw funds (with overdraft protection)
- View mini statement for a single account
- Display all accounts

## Prerequisites

| Requirement | Notes |
|---|---|
| C++ compiler | g++ / MSVC / MinGW |
| `sqlite3.exe` | Place in the same folder as the compiled binary or add to `PATH` |

Download the precompiled SQLite tools from https://www.sqlite.org/download.html.

## Build

```bash
g++ -o bank_sqlite bank_sqlite.cpp
```

## Run

```bash
./bank_sqlite      # Linux/macOS
bank_sqlite.exe    # Windows
```

The database file (`bankdb.db`) is created automatically in the working directory on first run.

## Project Structure

```
Activity/
├── bank_sqlite.cpp   # Main source file
└── README.md
```

## Notes

- Account numbers must be positive integers.
- Withdrawals are blocked if the account balance would go negative.
- Names containing apostrophes (e.g. O'Brien) are handled safely.
