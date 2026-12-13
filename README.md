# Food Delivery Management System

A console-based C++ food delivery management system. Customers can register, browse food, build a cart, and place orders. Administrators can manage food and riders, while riders can view assigned deliveries and their routes.

## Data structures

- **`src/admin.h`** — a singly linked list stores riders; a fixed-size array stores orders.
- **`src/customer.h`** — an array-backed stack stores cart items, so the most recently added item is removed first.
- **`src/product.h`** — an array stores foods and a binary search tree (BST) indexes food IDs for lookup.
- **`src/rider.h`** — an adjacency matrix represents delivery areas and roads; a queue holds waiting orders. Repeated edge relaxation finds delivery routes.
- **`src/main.cpp`** — the program entry point and console menus for administration, customers, and riders.

## Project layout

```text
.
├── data/
│   ├── area.txt
│   ├── customers.txt
│   ├── orders.txt
│   ├── products.txt
│   └── riders.txt
├── src/
│   ├── admin.h
│   ├── customer.h
│   ├── main.cpp
│   ├── product.h
│   └── rider.h
└── README.md
```

The text files in `data/` are the program's persistent records. Run the executable with the project root as its working directory so the `data/...` paths resolve.

## Compile and run

From the project root, compile with a C++ compiler such as g++:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic src/main.cpp -o food_delivery
```

Run on Linux or macOS:

```sh
./food_delivery
```

Run on Windows PowerShell:

```powershell
.\food_delivery.exe
```
