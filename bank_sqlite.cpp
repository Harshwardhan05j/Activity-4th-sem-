#include <iostream>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <climits>

using namespace std;

// Use a relative path so the DB is created next to the executable
const char *DB_PATH = "bankdb.db";

// ---------------------------------------------------------------------------
// Helper: escape single quotes inside SQL string values to prevent injection
// ---------------------------------------------------------------------------
void escapeSingleQuotes(const char *src, char *dst, size_t dstSize) {
    size_t j = 0;
    for (size_t i = 0; src[i] != '\0' && j + 2 < dstSize; i++) {
        if (src[i] == '\'') {
            dst[j++] = '\''; // SQLite escapes ' as ''
        }
        dst[j++] = src[i];
    }
    dst[j] = '\0';
}

// ---------------------------------------------------------------------------
// Execute a single SQL statement via the sqlite3 CLI
// ---------------------------------------------------------------------------
void executeSQLCommand(const char *query) {
    // Build: sqlite3.exe "DB_PATH" "QUERY"
    // Use double-quotes around the query so spaces in values work on Windows.
    // Inner double-quotes are escaped as \".
    char escaped[4096] = {0};
    size_t j = 0;
    for (size_t i = 0; query[i] != '\0' && j + 2 < sizeof(escaped); i++) {
        if (query[i] == '"') {
            escaped[j++] = '\\';
        }
        escaped[j++] = query[i];
    }
    escaped[j] = '\0';

    char command[6144];
    snprintf(command, sizeof(command),
             "sqlite3.exe \"%s\" \"%s\"", DB_PATH, escaped);

    int result = system(command);
    if (result != 0) {
        cout << "Database error. Make sure sqlite3.exe is in the same folder or on PATH.\n";
    }
}

// ---------------------------------------------------------------------------
// Initialise the database (create table if it doesn't exist)
// ---------------------------------------------------------------------------
void initDB() {
    const char *createTableSQL =
        "CREATE TABLE IF NOT EXISTS accounts "
        "(accNo INTEGER PRIMARY KEY, name TEXT NOT NULL, balance REAL NOT NULL);";
    executeSQLCommand(createTableSQL);
    cout << "Database initialised.\n";
}

// ---------------------------------------------------------------------------
// Create a new account
// ---------------------------------------------------------------------------
void createAccount() {
    int accNo;
    char name[100];
    double balance;

    cout << "Enter Account Number: ";
    if (!(cin >> accNo) || accNo <= 0) {
        cout << "Invalid account number.\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    cout << "Enter Name: ";
    cin.ignore();
    cin.getline(name, sizeof(name));
    if (strlen(name) == 0) {
        cout << "Name cannot be empty.\n";
        return;
    }

    cout << "Enter Initial Balance: ";
    if (!(cin >> balance) || balance < 0) {
        cout << "Invalid balance.\n";
        cin.clear();
        cin.ignore(INT_MAX, '\n');
        return;
    }

    // Escape name to handle apostrophes (e.g. "O'Brien")
    char safeName[200];
    escapeSingleQuotes(name, safeName, sizeof(safeName));

    char query[512];
    snprintf(query, sizeof(query),
             "INSERT INTO accounts (accNo, name, balance) VALUES (%d, '%s', %.2f);",
             accNo, safeName, balance);

    cout << "Creating account...\n";
    executeSQLCommand(query);
}

// ---------------------------------------------------------------------------
// Deposit or withdraw from an account
// ---------------------------------------------------------------------------
void updateBalance(int accNo, double amount, bool isDeposit) {
    if (amount <= 0) {
        cout << "Amount must be greater than zero.\n";
        return;
    }

    char query[300];
    if (isDeposit) {
        snprintf(query, sizeof(query),
                 "UPDATE accounts SET balance = balance + %.2f WHERE accNo = %d;",
                 amount, accNo);
        cout << "Processing deposit of " << amount << "...\n";
    } else {
        // Guard against overdraft
        snprintf(query, sizeof(query),
                 "UPDATE accounts SET balance = balance - %.2f "
                 "WHERE accNo = %d AND balance >= %.2f;",
                 amount, accNo, amount);
        cout << "Processing withdrawal of " << amount << "...\n";
    }

    executeSQLCommand(query);
}

// ---------------------------------------------------------------------------
// Print a mini statement for one account
// ---------------------------------------------------------------------------
void miniStatement(int accNo) {
    char query[200];
    snprintf(query, sizeof(query),
             "SELECT accNo, name, balance FROM accounts WHERE accNo = %d;", accNo);

    cout << "\n--- MINI STATEMENT ---\n";
    executeSQLCommand(query);
}

// ---------------------------------------------------------------------------
// Display all accounts
// ---------------------------------------------------------------------------
void displayAllAccounts() {
    const char *query = "SELECT accNo, name, balance FROM accounts;";
    cout << "\n--- ALL ACCOUNTS ---\n";
    executeSQLCommand(query);
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------
int main() {
    initDB();

    int choice;
    int accNo;
    double amount;

    do {
        cout << "\n--- BANK MENU (SQLite) ---\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Mini Statement\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                cout << "Enter Account Number: ";
                cin >> accNo;
                cout << "Enter Amount: ";
                cin >> amount;
                updateBalance(accNo, amount, true);
                break;

            case 3:
                cout << "Enter Account Number: ";
                cin >> accNo;
                cout << "Enter Amount: ";
                cin >> amount;
                updateBalance(accNo, amount, false);
                break;

            case 4:
                cout << "Enter Account Number: ";
                cin >> accNo;
                miniStatement(accNo);
                break;

            case 5:
                displayAllAccounts();
                break;

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid Choice! Please enter 1-6.\n";
        }

    } while (choice != 6);

    return 0;
}
