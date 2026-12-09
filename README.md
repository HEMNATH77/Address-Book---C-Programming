# ADDRESS BOOK – CONTACT MANAGEMENT SYSTEM

## 1. Project Description

The Address Book is a console-based application developed using C programming. It allows users to manage contact information such as name, mobile number, and email address.

The application supports creating, searching, editing, deleting, and displaying contacts. Contact details are stored in a CSV file so that the information can be accessed even after restarting the program.

## 2. Technologies Used

- Programming Language: C
- Concepts: Structures, Pointers, Functions, Arrays, File Handling, String Handling
- Storage: CSV File
- Compiler: GCC

## 3. Project Modules

The project is divided into the following files:

| File | Purpose |
|---|---|
| main.c | Displays the main menu and handles user choices. |
| contact.c | Contains contact operations and validation functions. |
| contact.h | Defines structures, constants, and function declarations. |
| file.c | Handles saving and loading contacts from the CSV file. |
| file.h | Contains file-handling function declarations. |
| populate.c | Contains sample contact information. |
| populate.h | Contains the population function declaration. |
| contacts.csv | Stores contact information permanently. |

## 4. Data Structure

The project uses two structures.

**Contact Structure**

Stores individual contact details:
- name – Stores the contact name.
- phone – Stores the mobile number.
- email – Stores the email address.

**AddressBook Structure**

- contacts – An array of Contact structures.
- contactCount – Maintains the total number of contacts.

The maximum contact capacity is defined as 100 using `MAX_CONTACTS`.

## 5. Main Functionalities

### 5.1 Create Contact
- Accepts the name, mobile number, and email address.
- Validates each input.
- Allows up to three attempts for each field.
- Adds the contact to the address book if all validations succeed.
- Saves the updated information into contacts.csv.

### 5.2 Search Contact
Allows searching for contacts using:
- Name
- Mobile number
- Email address

The program compares the entered value with stored contact details using `strcmp()` and displays the matching contact.

### 5.3 Edit Contact
Allows users to modify existing contact information.

The user can update:
- Contact name
- Mobile number
- Email address

If multiple contacts match the search value, the user can select the required contact. The updated information is validated before saving.

### 5.4 Delete Contact
Allows users to delete contacts using:
- Name
- Mobile number
- Email address

The program displays the selected contact and asks for confirmation before deletion.

It also provides an option to delete all contacts.

After deleting a contact, the remaining records are shifted one position to the left and the contact count is decreased.

### 5.5 List All Contacts
Displays all stored contacts with their:
- Name
- Mobile number
- Email address

It also displays the total number of contacts.

### 5.6 Save and Exit
Saves all contact details into the CSV file and terminates the program.

## 6. Input Validation

The project contains three validation functions.

**Name Validation – `name_validation()`**
- Name must contain at least 3 characters.
- Only alphabets and spaces are allowed.

**Mobile Validation – `mobile_validate()`**
- Mobile number must contain exactly 10 digits.
- The first digit must be between 6 and 9.
- Only numeric digits are allowed.
- Duplicate mobile numbers are not allowed.

**Email Validation – `email_validate()`**
- Must contain at least one lowercase letter.
- Must contain at least one digit.
- Must contain exactly one `@` symbol.
- Must contain a dot after the `@` symbol.
- Must end with `.com`.
- Only one dot is allowed after the `@` symbol.

## 7. File Handling

The project uses a CSV file named `contacts.csv` to store contact details.

Two important functions are used:

**saveContactsToFile()**
- Opens the CSV file in write mode.
- Writes the column headings.
- Stores all contact records.
- Closes the file after writing.

**loadContactsFromFile()**
- Opens the CSV file in read mode.
- Reads and skips the header.
- Retrieves contact details using `fscanf()`.
- Stores the records in the AddressBook structure.

This allows contact information to remain available when the application is restarted.

## 8. Program Execution Flow

1. The program starts from `main()`.
2. `initialize()` loads existing contacts from the CSV file.
3. The main menu is displayed.
4. The user selects an operation.
5. The corresponding function is executed.
6. Contact information is updated when required.
7. Changes are saved to the CSV file.
8. The program exits when the user selects Save and Exit.

## 9. Conclusion

The Address Book project demonstrates the practical implementation of C programming concepts such as structures, arrays, pointers, functions, string operations, and file handling.

It provides basic contact management operations and uses CSV file storage to maintain contact information between program executions.