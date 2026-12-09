# Personal Expense Tracker

A menu-driven command-line Personal Expense Tracker written in C using structures, string parsing, and CSV file handling.

## Features
- **Add Expense:** Appends new records to `Expenses.csv` with duplicate ID validation.
- **View All Expenses & Grand Total:** Displays all stored records in a formatted console table alongside total spending.
- **Filter by Category:** Searches records by category and calculates the category subtotal.
- **Delete Expense by ID:** Safely removes records using temporary file replacement (`remove` / `rename`).
- **Sample Dataset:** Ships with 50 sample records in `Expenses.csv` for immediate testing.

## How to Compile & Run

### Using GCC (Windows / Linux / macOS)
```bash
gcc expense_tracker.c -o expense_tracker
./expense_tracker
```
*(On Windows Command Prompt, run `expense_tracker.exe` instead of `./expense_tracker`.)*

## Sample Output
```text
===== PERSONAL EXPENSE TRACKER =====
1. Add Expense
2. View All Expenses
3. Filter by Category
4. Delete Expense
5. Exit
Enter your choice: 2
----------------------------------------------------
ID     | Category        | Amount       | Date
----------------------------------------------------
101    | Food            | Rs.250.00    | 01/11/2026
102    | Travel          | Rs.120.50    | 02/11/2026
----------------------------------------------------
Total amount: Rs.370.50
```
