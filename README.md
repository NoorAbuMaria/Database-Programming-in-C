```markdown
# Custom Database Management System (DBMS) Simulation

**Author:** Noor Abu Maria  
**Institution:** Al-Hussain Technical University (HTU)  
**Course:** Database Programming (30201401)  
**Supervisor:** Dr. Samir Tartir  

## Overview
This repository contains the final assignment project for the Database Programming course. It features a custom-built, lightweight Database Management System (DBMS) simulation developed in C. The project focuses on core DBMS functionalities, including custom data structures for storage, user interface development, and thread-safe concurrency control. 

While the architectural reports cover the design of a Vending Machine DBMS, the C implementation provided serves as a robust engine demonstrating CRUD operations, indexing, and lock-based concurrency control for a resource booking and management domain.

## Key Features
* **Role-Based Command-Line Interface (CLI):** Separate interactive menus for Administrators and Customers.
* **Concurrency Control:** Utilizes POSIX threads (`pthread`) and mutex locks (`Customerlock`, `Employeelock`, `Paymentlock`, etc.) to ensure data consistency and prevent race conditions during parallel data processing.
* **Custom Storage Engine:** Implements in-memory data structures, including Hash Tables, to simulate storage and buffer managers.
* **Entity Management:** Provides simulated SQL/CRUD functionality to manage records for:
  * Customers
  * Employees
  * Resources
  * Bookings
  * Payments
* **Clean Code Architecture:** Emphasizes modular functions, structured entities, and clean standard data types.

## File Structure
* `Final_Project_Code.c`: The core C application containing the data structures, multithreading logic, and CLI menus.
* `Database Programing Final Assignment.docx`: Comprehensive assignment report covering the conceptual, logical, and physical design of the database, evaluation of indexing, and breakdown of standard DBMS concurrency control techniques.
* `Vending Machine DBMS_AB_Database Programming 3 2024-2025 - Spec .pdf`: The official assignment brief and specification outlining the learning objectives and grading criteria.

## Prerequisites
To compile and run the C program, you will need:
* A C compiler (e.g., `gcc`)
* POSIX threads library (typically included in UNIX-like environments)

## Compilation and Execution

1. Open a terminal and navigate to the project directory.
2. Compile the source code using `gcc` and link the pthread library:
   ```bash
   gcc Final_Project_Code.c -o dbms_simulation -lpthread

```

3. Execute the compiled program:
```bash
./dbms_simulation

```



## Usage Instructions

Upon launching the application, you will be presented with the Main Menu:

1. **Admin Menu:** Requires administrative access to manage overall resources, view system-wide reports, and oversee employee/customer data.
2. **Customer Menu:** Allows standard users to view their profiles, book resources, and manage payments.

Follow the on-screen numeric prompts to navigate through the sub-menus and execute database operations.

## Acknowledgments

Special thanks to the HTU faculty and Dr. Samir Tartir for the guidance provided throughout the Database Programming course.

```

```
