==========================
Hospital Management System
==========================


Project Overview
----------------
The Hospital Management System is a C++ console-based application designed to manage hospital patient information and daily hospital operations.

This project helps hospital staff register patients, manage check-ups, record treatments, organize patient priorities, manage billing, and view medical history.

It uses C++ Object-Oriented Programming (OOP) and Data Structures to organize and manage patient records efficiently.

Features
--------

1. Register New Patient
   - Add new patient information.
   - Store patient ID, name, age, gender, phone number, and address.
   - Prevent duplicate patient IDs.

2. Manage Check-up
   - Add patient check-up records.
   - Store check-up date, time, and notes.
   - Manage the check-up queue using FIFO (First In, First Out).

3. Manage Patient Priority
   - Assign patient priority:
     - High
     - Medium
     - Low
   - Display patients according to priority.

4. Manage Treatment
   - Record patient symptoms.
   - Save treatment information.
   - Store doctor recommendations.

5. Manage Billing
   - Add check-up and treatment costs.
   - Calculate total bills.
   - Update payment status.
   - View patient bills.

6. View Medical History
   - View previous check-ups.
   - View previous treatments.
   - Display patient medical records.

7. Search Patient
   - Search for a patient using their ID.

8. Update Patient Information
   - Modify existing patient details.

9. Display All Patients
   - View all registered patients and their information.

10.Delete Patient
    - Remove patient records from the system.

11.File Management
    - Save patient information automatically.
    - Load existing records when the program starts.
    - Export patient reports to CSV files that can be opened in Microsoft Excel.

Technologies Used
-----------------

- Programming Language: C++
- IDE: Visual Studio Code / Code::Blocks / Dev-C++
- Data Structures:
  - Singly Linked List
  - Queue
  - Priority Queue
  - Vector
- File Handling: Text File and CSV File
- C++ Libraries
  - iostream
  - string
  - vector
  - queue
  - fstream
  - iomanip
  - filesystem

Project Structure
-----------------

   Hospital-Management-System/
   │
   ├── Hospital-Management-System.cpp
   │
   ├── patients_data.txt
   │
   ├── patients_report.csv
   │
   └── README.md


Note: The two data files are generated automatically when the program saves patient information.

======================
How to Run the Project
======================

Step 1: 

- Download Zip code
- Extract code

Step 2: Open the Project

Open the project in your folder and find address file after cmd  
*** Write 

- dir 
- g++ -std=c++17 *.cpp -o hospital.exe
- hospital.exe

=========
Main Menu
=========

When the program starts, the following menu will appear:

========== HOSPITAL PATIENT MANAGEMENT SYSTEM ==========

1. Register New Patient
2. Manage Check-up
3. Manage Patient Priority
4. Display Patients by Priority
5. Manage Treatment
6. Manage Billing
7. View Medical History
8. Search Patient
9. Update Patient Information
10. Display All Patients
11. Delete Patient
0. Exit

========================================================
Enter your choice:



============
Data Storage
============

The system uses two files:

| File                  |                 Purpose                        |
| patients_data.txt     | Stores patient information and medical records |
| patients_report.csv   | Exports patient reports for Microsoft Excel    |

The system automatically loads previously saved patient records when it starts.

If no patient records exist, the program creates 20 sample patients for demonstration.

===================
Learning Objectives
===================

Through this project, we practice:
- Understanding Object-Oriented Programming in C++.
- Implementing Singly Linked Lists.
- Using Queue and Priority Queue.
- Managing patient information with structures and classes.
- Applying file handling to save and load data.
- Using vectors to store check-up and treatment records.
- Building a menu-driven console application.
- Applying basic input validation.

===================
Project Information
===================

Project Name: Hospital Management System

Project Type: C++ Console Application

Purpose: Student Academic Project

Main Focus: Patient Management, Data Structures, and File Handling.



*This project is developed for educational purposes as part of our C++ programming and Data Structures studies.*
