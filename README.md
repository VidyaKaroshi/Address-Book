Address Book Management System
Overview

The Address Book Management System is a console-based application developed in C for efficiently managing contact information. The application allows users to create, search, update, delete, and view contacts while ensuring data integrity through validation mechanisms. Contact information is stored in a CSV file, enabling persistent storage across multiple executions of the program.

Features
Contact Management
Add new contacts
Search existing contacts
Edit contact information
Delete contacts
Display all stored contacts
Search Functionality
Search contacts by Name
Search contacts by Mobile Number
Search contacts by Email Address
Data Validation
Mobile number validation
Must contain exactly 10 digits
Must begin with 6, 7, 8, or 9
Email validation
Valid email format verification
Supports Gmail domain validation
Duplicate entry prevention
Prevents duplicate phone numbers
Prevents duplicate email addresses
Data Persistence
Stores contact information in CSV format
Loads existing contacts during program startup
Saves updated contacts before program termination
Technical Concepts Used
C Programming
Structures
Pointers
Arrays
Functions
File Handling
String Manipulation
Data Validation Techniques
Modular Programming
Menu-Driven Application Design
Project Architecture

The application is divided into multiple modules to improve code organization and maintainability:

Header File
Structure definitions
Function declarations
Source Files
Contact management operations
Validation functions
File handling operations
User interface and menu handling
Data Storage
CSV-based database for contact persistence
File Handling Operations

The project utilizes file handling functions to:

Read contact records from a CSV file
Store contact records into a CSV file
Maintain data consistency between executions

Functions used:

fopen()
fclose()
fprintf()
fscanf()
String Operations Used

The project extensively uses standard C string handling functions:

strlen()
strcpy()
strcmp()
strstr()

These functions are used for validation, searching, comparison, and data manipulation.

Key Learning Outcomes

Through this project, the following concepts were strengthened:

Structured programming
Modular code organization
File management in C
Input validation techniques
String processing
Data storage and retrieval
Problem-solving and debugging
User-friendly console application development
Future Enhancements
Contact sorting (Alphabetical Order)
Partial name search
Multiple phone numbers per contact
Multiple email addresses per contact
Dynamic memory allocation
Backup and restore functionality
Enhanced user interface
Author

Vidya Karoshi
Developed as a C programming project to demonstrate proficiency in data structures, file handling, string manipulation, validation techniques, and modular software development.