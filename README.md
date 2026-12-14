# Food Delivery Management System

**It's a Data Structure lab project.** It is a team project developed to apply core data structures in a practical console-based C++ application.

The system simplifies food ordering and shopping through an organized interface for customers, administrators, and riders. It uses text files for persistent storage and demonstrates multiple data structures working together.

## Goals

- Develop a console-based prototype in C++.
- Apply six data structures across the project.
- Simplify food ordering and shopping.
- Manage customers and food orders.
- Reduce manual work and make the process organized and efficient.

## Features

- Customer registration and login.
- Food browsing and search.
- Cart, bill, and order creation.
- Automatic rider assignment.
- Text-file storage.
- Shortest-route calculation for riders.
- Separate administration, customer, and rider menus.

## Our Team

| Member | Module | Data structure |
|---|---|---|
| Madhusudan Biswas | Main program and admin | Linked list + Array |
| Md. Nastayeen Chowdhury Sahitto | Customer | Stack |
| Md. Shuvo Hassen | Food | Array + Binary Search Tree |
| MD. Ibrahim Hossain | Rider and delivery | Queue + Graph |

## Data Structures

| File | Data structure | Purpose |
|---|---|---|
| `src/admin.h` | Singly linked list and array | Store and manage riders and orders |
| `src/customer.h` | Array-based stack | Add, remove, clear, and bill cart items |
| `src/product.h` | Array and binary search tree | Store foods and quickly search by food ID |
| `src/rider.h` | Queue and adjacency matrix | Queue waiting orders and represent delivery routes |
| `src/main.cpp` | Console menus | Coordinate administration, customer, and rider actions |

**Routing:** The rider module uses repeated edge relaxation on the area graph to calculate the shortest route from the shop to a delivery area.

## Project Layout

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

The text files in `data/` are the program's persistent records. Run the executable from the project root so all `data/...` paths resolve correctly.

## Compile and Run

From the project root, compile with g++:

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
