# SecureBank ATM System

A robust, secure, and modular ATM simulation written in C for the terminal.

## Features

- **Account Management**: Create accounts with secure password protection.
- **Transactions**: Deposit and withdraw funds with real-time balance updates.
- **Denomination Logic**: Calculates and displays the exact bill count for withdrawals.
- **History Tracking**: detailed transaction logs with timestamps.
- **Admin Console**: Special administrative access for generating system-wide reports.

## Getting Started

### Prerequisites

- GCC Compiler
- Make (optional, but recommended)

### Compilation

You can compile the project using the provided Makefile or manually with gcc.

**Using Make:**
```bash
make
```

**Using GCC manually:**
```bash
gcc -Wall -Wextra -std=c99 src/*.c -o atm
```

### Running the Application

**Using Make:**
```bash
make run
```

**Manually:**
```bash
./build/atm
# or
./atm.exe
```

## Usage Guide

1. **Create Account**: Choose option `[C]` to create a new bank account.
2. **Login**: Use your credentials to access the account.
3. **Operations**:
   - Withdraw: Enter amount (must be multiple of 10).
   - Deposit: Add funds to your account.
   - History: View your last transactions.
   - Extreme Values: See your highest/lowest transactions.
4. **Admin**: Access specialized reports using the admin password (`admin123`).

## Project Structure

- `src/`: Source code files (.c and .h)
- `build/`: Compiled executables (auto-generated)
- `Makefile`: Build automation script

## Author

Bilal - Programming Fundamentals Project
