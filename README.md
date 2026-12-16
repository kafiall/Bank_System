# 🏦 Bank Management System (C++)

A simple console-based Bank Management System developed using **C++**. This project allows users to manage bank clients and perform basic banking operations through an interactive menu.

## 📌 Project Overview

The Bank Management System is a beginner-friendly C++ project that simulates basic banking operations. It uses file handling to store and manage client information, allowing data to persist even after the program is closed.

The project focuses on practicing fundamental C++ concepts, including structures, functions, vectors, enums, file handling, and data manipulation.

## ✨ Features

### Client Management
- **Show All Clients:** Display a list of all registered clients.
- **Add New Client:** Register new clients with unique account numbers.
- **Delete Client:** Remove an existing client after confirmation.
- **Update Client:** Modify client information.
- **Find Client:** Search for a client using their account number.

### Banking Transactions
- **Deposit:** Add money to a client's account.
- **Withdraw:** Withdraw money while checking the available balance.
- **Total Balances:** Display all clients' balances and calculate the total balance.

### Data Storage
- Client information is stored in a text file (`Clients.txt`).
- Data is automatically loaded when the application starts.
- Changes are saved to the file to maintain data persistence.

## 🛠️ Technologies & Concepts

- **Language:** C++
- **File Handling:** `fstream`
- **Data Structures:** `struct` and `vector`
- **Functions:** Modular programming
- **Enums:** Menu and transaction management
- **String Manipulation:** Splitting and converting records

## 📂 Project Structure

```text
Bank-Management-System/
│
├── main.cpp
├── Clients.txt
└── README.md
```

> `Clients.txt` is created or populated automatically when client records are added.

## 📋 Data Format

Client records are stored in `Clients.txt` using the following format:

```text
AccountNumber#//#PinCode#//#Name#//#Phone#//#Balance
```

Each client is stored on a separate line.

## 🎯 Learning Objectives

This project was developed to practice and improve my understanding of:

- Working with structures and vectors in C++.
- Reading from and writing to text files.
- Organizing code into reusable functions.
- Implementing CRUD operations (Create, Read, Update, Delete).
- Building menu-driven console applications.
- Handling basic banking transactions and balance calculations.

## 🔮 Future Improvements

- Add input validation and error handling.
- Implement client authentication.
- Improve transaction history management.
- Add more advanced banking operations.
- Improve the user interface.

## 👨‍💻 Author

**Abdelkafi Allouni**

- LinkedIn: [kafi-aln](https://www.linkedin.com/in/kafi-aln/)

---

⭐ If you find this project useful, feel free to give it a star!
