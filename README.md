# Final_Project_ABOYTES_ARATA
# Polar Express Shipping System

## Project Overview

The Polar Express Shipping System is a C++ command-line application that simulates an e-commerce, inventory management, and shipping system.

The project demonstrates the practical implementation of various data structures and algorithms through customer account management, product sorting, order processing, shipping route calculations, and delivery prioritization.

## Requirements

- C++ compiler supporting C++11 or newer
- GNU C++ compiler (G++) or Microsoft Visual C++
- Command-line terminal

The program utilizes the following standard C++ libraries:

- `<iostream>`
- `<string>`
- `<vector>`

No external libraries are required.

## Installation

Clone this GitHub repository using the following command:

```bash
git clone <[repository-url](https://github.com/404-H-Arata-Not-Found/Final_Project_ABOYTES_ARATA)>
```

Alternatively, download the repository by selecting **Code > Download ZIP** on GitHub and extracting the downloaded files.

Open a terminal and navigate to the downloaded repository directory.

## Compilation and Execution

### Windows (G++ / MinGW)

Compile the program:

```bash
g++ -std=c++11 PolarExpressShipping_Final.cpp -o PolarExpressShipping.exe
```

Run the program:

```powershell
.\PolarExpressShipping.exe
```

### Linux and macOS

Compile the program:

```bash
g++ -std=c++11 PolarExpressShipping_Final.cpp -o PolarExpressShipping
```

Run the program:

```bash
./PolarExpressShipping
```

### Microsoft Visual C++ (Alternative)

Open the Developer Command Prompt for Visual Studio.

Compile the program:

```cmd
cl /EHsc /std:c++14 PolarExpressShipping_Final.cpp /Fe:PolarExpressShipping.exe
```

Run the program:

```cmd
PolarExpressShipping.exe
```

## Default User Accounts

The program includes four predefined accounts for demonstration and testing.

| User ID | Account Type | Membership Tier |
|---|---|---|
| 1 | Customer | Basic |
| 2 | Customer | Polar |
| 3 | Customer | Express |
| 100 | Administrator | N/A |

Enter the corresponding user ID at the login prompt.

Enter `-1` to register a new customer account or `0` to exit the program.

## Program Features

### Customer Features

- Account registration
- Product inventory browsing
- Product sorting by price, name, and stock quantity
- Order creation and processing
- Shipping destination selection
- Membership-based shipping cost calculations

### Administrator Features

- Inventory and stock monitoring
- Shipping destination viewing
- Distribution center network visualization through console output
- Priority-based delivery processing
- Registered user viewing

## Data Structures and Algorithms

| Data Structure or Algorithm | Application |
|---|---|
| Structures | Representation of users, products, orders, and locations |
| Arrays | User accounts, inventory, and order items |
| Vectors | Dynamic storage of pending deliveries |
| Linear Search | User and product identification |
| Bubble Sort | Product sorting and filtering |
| Weighted Undirected Graph | Distribution center network |
| Adjacency Matrix | Representation of shipping connections |
| Dijkstra's Algorithm | Shortest shipping route calculation |
| Max Heap | Priority-based delivery processing |

## Known Limitations

- Data is stored in memory and resets when the program terminates.
- User authentication relies on user IDs rather than passwords.
- The application operates through a command-line interface.
- The system is intended as an educational prototype.

## Authors

- Keani Aboytes
- Humphrey Arata
