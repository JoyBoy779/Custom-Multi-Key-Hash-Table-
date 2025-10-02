# Custom Multi-Key Hash Table for Banking Data

## Project Overview

This project implements a highly optimized **Custom Multi-Key Hash Table** in C++ designed specifically for rapid data retrieval and management of banking records. By supporting multiple independent lookup keys (account number, email, and phone number), the system ensures consistent **O(1)** average time complexity for all fundamental database operations (CRUD).

---

## 🚀 Features & Optimization

This system is built for performance and scalability, focusing on core data structure principles:

* **Multi-Key Indexing:** Supports simultaneous rapid lookup using three distinct, independent key types: **Account Number**, **Email Address**, and **Phone Number**.
* **Optimal Performance:** Achieves **O(1) average time complexity** for all key operations (Insert, Lookup, and Delete), crucial for large-scale banking systems.
* **Efficient CRUD Operations:** Seamlessly handles **Create, Read, Update, and Delete** operations across all key types, maintaining data synchronization across the entire structure.
* **Collision Resolution:** Employs **linked list chaining** within hash buckets to effectively manage collisions, ensuring stable performance even under high load.
* **Robust Memory Management:** Utilizes C++ **`std::shared_ptr`** for robust memory handling, guaranteeing correct object lifecycle management and preventing dangling pointers.

---

## 🛠️ Technology Stack

* **Language:** C++ (C++17 standard)
* **Data Structures:** Custom Hash Table, `std::vector`, `std::list`
* **Key Libraries:** `<chrono>`, `<memory>`

---

## Performance Metrics

Performance tests were conducted using a synthetic dataset of **5,000 unique records** to validate the $O(1)$ complexity claims.

| Operation | Time Complexity | Average Result | Verification |
| :--- | :--- | :--- | :--- |
| **Bulk Insertion (5,000 Records)** | $O(1)$ average | $\approx 0.004 \text{ ms/record}$ | High-speed data entry. |
| **Individual Lookup (Account Key)** | $O(1)$ average | $\approx 0.0007 \text{ ms/query}$ | Ultra-fast key access. |
| **Coordinated Deletion** | $O(1)$ average | $\approx 0.0025 \text{ ms}$ total | Fast, synchronized removal across 3 tables. |
| **Cross-Key Update Integrity** | $O(1)$ (Lookup/Delete/Insert) | Successfully verified | Confirms data consistency during key changes. |

---

## 📂 Project Structure

The project is structured into multiple header files (`.h`) for clear separation of concerns:

| File | Description |
| :--- | :--- |
| `BankRecord.h` | Defines the `BankRecord` structure (data payload). |
| `HashBase.h` | Abstract base class defining the hash node (`HashNode`) using `std::shared_ptr` and the bucket structure. |
| `AccountHash.h` | Derived hash table implementing account number hashing and key-specific CRUD. |
| `EmailHash.h` | Derived hash table implementing email hashing and key-specific CRUD. |
| `PhoneHash.h` | Derived hash table implementing phone hashing and key-specific CRUD. |
| `MultiKeyHash.h` | The central class that manages and coordinates operations across the three underlying hash tables. |
| `main.cpp` | Contains the stress testing and edge case verification suite for performance analysis. |

---

## ⚙️ How to Compile and Run

This project can be compiled using a standard C++ compiler (like g++ or Clang).

1.  **Clone the repository:**
    ```bash
    git clone [YOUR-REPO-LINK]
    cd multi-key-hash-table
    ```

2.  **Compile using g++:**
    ```bash
    g++ -std=c++17 BankRecord.h HashBase.h AccountHash.h EmailHash.h PhoneHash.h MultiKeyHash.h main.cpp -o banking_db
    ```

3.  **Execute the stress test:**
    ```bash
    ./banking_db
    ```

The output will display the full performance log, including insertion times, bulk query times, individual key lookup times, and the verification of CRUD and cross-key update integrity.