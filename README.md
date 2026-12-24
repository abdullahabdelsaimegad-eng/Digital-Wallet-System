# Digital Wallet & Payment System

A C++ console-based digital wallet and payment management system developed as a team project.

The system simulates essential digital wallet operations, including user management, wallet management, financial transactions, payment processing, and fraud detection.

## Project Overview

The Digital Wallet & Payment System is designed to demonstrate the practical application of Object-Oriented Programming, Data Structures, Algorithms, and Software Design Patterns in a real-world-inspired financial application.

The application provides two main roles:

- **Customer:** Manages wallets and performs financial operations.
- **Administrator:** Monitors users, wallets, transactions, and fraud alerts.

Data is stored locally using JSON files to support persistence between application sessions.

## Features

### User Management
- User registration and authentication.
- Role-based access control.
- Customer and administrator interfaces.
- Account status management.

### Wallet Management
- Create and manage wallets.
- Track wallet balances.
- Manage wallet statuses.
- Support multiple wallets per user.

### Payment & Transactions
- Process different payment methods.
- Deposit and withdrawal operations.
- Wallet-to-wallet transfers.
- Maintain transaction history.
- Track transaction statuses.

### Fraud Detection
- Rule-based fraud detection.
- Transaction risk scoring.
- Fraud alert generation.
- Prioritization of suspicious transactions.
- Administrator fraud monitoring dashboard.

## Data Structures & Algorithms

One of the main objectives of this project is implementing and applying data structures to solve practical problems.

| Data Structure | Application |
|---|---|
| AVL Tree | Efficient user indexing and searching |
| Doubly Linked List | Managing transaction history |
| Graph (Adjacency List) | Representing wallet transfer relationships |
| Max Heap / Priority Queue | Prioritizing fraud alerts |

The project focuses on understanding how data structures work internally and applying them without relying on STL containers for the core data structure implementations.

## Object-Oriented Programming & Design Patterns

The project applies several OOP concepts, including:

- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- Composition
- Separation of Responsibilities

**Design Pattern: Strategy Pattern**

The Strategy Design Pattern is used to support different payment methods through a common payment interface, allowing payment implementations to be handled independently.

## Technologies Used

- C++
- C++17
- Object-Oriented Programming
- Data Structures & Algorithms
- CMake
- JSON
- nlohmann/json
- Microsoft Visual Studio / MSVC

## Project Structure

```text
Digital-Wallet-System/
│
├── Data/
│   ├── users.json
│   ├── wallets.json
│   ├── transactions.json
│   └── fraud_alerts.json
│
├── DataStructures/
│   ├── AVLTree.h
│   ├── DoublyLinkedList.h
│   ├── WalletGraph.h
│   └── MaxHeap.h
│
├── Models/
│
├── Payments/
│
├── Repositories/
│
├── Services/
│
├── Storage/
│
├── UI/
│
├── external/
│   └── nlohmann/
│       └── json.hpp
│
├── CMakeLists.txt
├── main.cpp
├── run.bat
└── README.md
```

## Requirements

Before building the project, make sure you have:

- Windows
- A C++17-compatible compiler
- CMake 3.20 or later
- Microsoft Visual Studio Build Tools or Visual Studio with C++ development tools

## Build & Run

### 1. Clone the Repository

```bash
git clone https://github.com/abdullahabdelsaimegad-eng/Digital-Wallet-System.git
```

### 2. Navigate to the Project Directory

```bash
cd Digital-Wallet-System
```

### 3. Configure the Project

```bash
cmake -S . -B build
```

### 4. Build the Project

```bash
cmake --build build --config Debug
```

### 5. Run the Application

```powershell
.\build\Debug\DigitalWallet.exe
```

Alternatively, on Windows, you can run:

```powershell
.\run.bat
```

## Data Persistence

The application uses JSON files to store:

- User accounts
- Wallet information
- Transaction records
- Fraud alerts

The application loads stored data when it starts and saves updated information during its operation.

The repository's initial data files are intentionally empty to avoid publishing personal or testing data.

## Security & Limitations

This project is an educational simulation and is not intended for real financial transactions.

Some security limitations remain, including:

- The current password hashing approach is not suitable for production systems.
- Administrator account provisioning requires a more secure configuration.
- The application uses local JSON storage rather than a secure production database.
- It does not integrate with real banking or payment gateways.

These limitations provide opportunities for future improvements.

## Team Members

**Team Leader**
- Abdullah Abdelsamie Hendawy

**Team Members**
- Rawan Abdelraouf
- Abdullah Mohamed
- Ali Arafa
- Hena Mahmoud
- Sarah Saleh

## Project Purpose

This project was developed to strengthen practical knowledge of C++, Object-Oriented Programming, Data Structures, Algorithms, and Software Design Principles through building a complete application.

---

**Digital Wallet & Payment System — Academic Team Project.**