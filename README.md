# SWYNEX – Calculate Invoice Totals

## Project Description
This project is developed as part of the SWYNEX Technologies Internship.

The main objective is to calculate invoice totals using inventory data stored in a CSV file. The program is developed using the C programming language.

## Technologies Used
- Programming Language: C
- IDE: Code::Blocks
- Compiler: GCC
- Input Format: CSV

## Project Structure

```text
SWYNEX-calculate-invoice-totals/
│
├── main.c
├── practice-data.csv
├── output/
│   └── sample-output.txt
├── tests/
│   └── validation-results.csv
└── README.md
```

## Input Dataset
The input CSV file contains the following fields:

- `item_id` – Unique item identifier
- `name` – Item name
- `quantity` – Requested quantity
- `unit_price` – Price per item in cents
- `stock` – Available stock

## Calculation

**Item Total = Quantity × Unit Price**

**Invoice Total = Sum of all valid item totals**

All monetary calculations are performed using integer cents.

## Validation Rules
1. Quantity must be greater than zero.
2. Unit price must not be negative.
3. Available stock must not be negative.
4. Requested quantity must not exceed available stock.
5. Invalid records are rejected, while valid records continue to be processed.
6. Missing input files are handled with an error message.

## How to Run
1. Open the project in Code::Blocks.
2. Make sure `practice-data.csv` is available in the program's working directory.
3. Build the project.
4. Click **Build and Run** or press `F9`.
5. View the invoice results in the console.

## Validation Results

| Test Case | Description | Expected Result |
|---|---|---|
| T01 | Normal input | 17 accepted, 7 rejected |
| T02 | Missing input file | Error message displayed |
| T03 | Insufficient stock | Invalid item rejected |

## Sample Result

- Total records: 24
- Accepted items: 17
- Rejected items: 7
- Invoice Total: **23361 cents**

## Assumptions and Limitations
- Unit prices are treated as integer cents.
- No tax or discount is included.
- Invalid items are skipped instead of rejecting the entire invoice.
- The program reads a predefined CSV input file.
- The CSV parser is designed for simple comma-separated fields and does not support quoted fields containing commas.

## Conclusion
The project successfully demonstrates invoice total calculation using C programming, CSV file handling, input validation and integer arithmetic.
