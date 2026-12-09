#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

// ------------------------------ Listing the contacts in the structure(AddressBook) ---------------

void listContacts(AddressBook *addressBook, int sortCriteria)
{
    loadContactsFromFile(addressBook);

    printf("\n");
    printf("============================================================\n");
    printf("                     CONTACT DIRECTORY                      \n");
    printf("============================================================\n");

    if (addressBook->contactCount == 0)
    {
        printf("\n              No contacts available!\n");
        printf("============================================================\n");
        return;
    }

    printf("\n");
    printf(" Total Contacts : %d\n", addressBook->contactCount);
    printf("------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("\n");
        printf(" Contact No : %d\n", i + 1);
        printf("------------------------------------------------------------\n");
        printf(" Name       : %s\n", addressBook->contacts[i].name);
        printf(" Mobile     : %s\n", addressBook->contacts[i].phone);
        printf(" Email      : %s\n", addressBook->contacts[i].email);
        printf("------------------------------------------------------------\n");
    }

    printf("\n                 END OF CONTACT LIST\n");
    printf("============================================================\n");
}

// -------------------------- Loading Previously Saved Contacts from the file --------------

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

// -------------------------- Saving Contacts from the structure to the contacts.csv file -----------------

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}

// ------------------------------ Creation of New Contact ---------------------------

void createContact(AddressBook *addressBook)
{
    printf("\n");
    printf("============================================================\n");
    printf("                      CREATE CONTACT                        \n");
    printf("============================================================\n");

    printf("\n Enter the contact details below:\n");
    printf("------------------------------------------------------------\n");

// -------------------------------------------- Name ---------------------------------------------------

    int name_res = 0;
    int name_attempt_count = 0; 

    do {
        printf("\n Enter Contact Name  : ");
        scanf(" %49[^\n]", addressBook->contacts[addressBook->contactCount].name);

        name_res = name_validation(addressBook, addressBook->contactCount);

        if (name_res == 0) {
            name_attempt_count++;
            printf(" Invalid name! Please try again.\n");
        }

    } while (name_res == 0 && name_attempt_count < 3);  //Stop contact creation if name validation fails after 3 attempts

    if (name_res == 0) {
        printf("\n------------------------------------------------------------\n");
        printf(" Attempts exceeded. Please try again later.\n");
        printf("============================================================\n");
        return;
    }

// ------------------------------------------- Mobile Number ----------------------------------------------

    int result = 0;
    int mobile_attempt_count = 0;

    do {
        printf("\n Enter Contact's Mobile number : ");
        scanf("%14s", addressBook->contacts[addressBook->contactCount].phone);

        result = mobile_validate(addressBook, addressBook->contactCount);

        if (result == 0) {
            mobile_attempt_count++;
            printf(" Invalid mobile number! Please try again.\n");
        }

    } while (result == 0 && mobile_attempt_count < 3); // Stop contact creation if mobile validation fails after 3 attempts

    if (result == 0) {
        printf("\n------------------------------------------------------------\n");
        printf(" Attempts exceeded. Please try again later.\n");
        printf("============================================================\n");
        return;
    }

// ---------------------------------------- Email -------------------------------------------------

    int res_email = 0;
    int email_attempt_count = 0;

    do {
        printf("\n Enter the Email  : ");
        scanf("%49s", addressBook->contacts[addressBook->contactCount].email);

        res_email = email_validate(addressBook, addressBook->contactCount);

        if (res_email == 0) {
            email_attempt_count++;
            printf(" Invalid email! Please try again.\n");
        }

    } while (res_email == 0 && email_attempt_count < 3); // Stop contact creation if email validation fails after 3 attempts

    if (res_email == 0) {
        printf("\n------------------------------------------------------------\n");
        printf(" Attempts exceeded. Please try again later.\n");
        printf("============================================================\n");
        return;
    }
    
    // Increment contact count only after all three fields pass validation

    addressBook->contactCount++;

    // Save the newly created contact to the CSV file

    saveContactsToFile(addressBook);

    printf("\n");
    printf("============================================================\n");
    printf("              CONTACT CREATED SUCCESSFULLY!                \n");
    printf("============================================================\n");
    printf(" Name   : %s\n", addressBook->contacts[addressBook->contactCount - 1].name);
    printf(" Mobile : %s\n", addressBook->contacts[addressBook->contactCount - 1].phone);
    printf(" Email  : %s\n", addressBook->contacts[addressBook->contactCount - 1].email);
    printf("============================================================\n");
}



void searchContact(AddressBook *addressBook)
{
    int search_choice;

    do
    {
        printf("\n");
        printf("============================================================\n");
        printf("                      SEARCH CONTACT                         \n");
        printf("============================================================\n");
        printf("  [1]  Search by Name                                        \n");
        printf("  [2]  Search by Phone Number                                \n");
        printf("  [3]  Search by Email                                       \n");
        printf("  [4]  Back to Main Menu                                     \n");
        printf("------------------------------------------------------------\n");
        printf("  Enter your choice: ");

        scanf("%d", &search_choice);

        switch(search_choice)
        {
            case 1:
            {
                char search_name[50];
                int found_name = 0;

                printf("\n------------------------------------------------------------\n");
                printf("                     SEARCH BY NAME                          \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter name: ");
                scanf(" %49[^\n]", search_name);

                // Compare the entered name with all stored contacts

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].name, search_name) == 0)
                    {
                        printf("\n============================================================\n");
                        printf("                     CONTACT FOUND                           \n");
                        printf("============================================================\n");
                        printf(" Name   : %s\n", addressBook->contacts[i].name);
                        printf(" Phone  : %s\n", addressBook->contacts[i].phone);
                        printf(" Email  : %s\n", addressBook->contacts[i].email);
                        printf("============================================================\n");

                        found_name = 1;  // Mark contact as found
                        break;
                    }
                }


                // Display message if no matching name exists

                if(found_name == 0)
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("                 CONTACT NOT FOUND!                          \n");
                    printf("------------------------------------------------------------\n");
                }

                break;
            }

            case 2:
            {
                char search_phone[20];
                int found_phone = 0;

                printf("\n------------------------------------------------------------\n");
                printf("                  SEARCH BY PHONE                            \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter phone number: ");
                scanf(" %19s", search_phone);

                // Compare the entered phone number with stored contacts

                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].phone, search_phone) == 0)
                    {
                        printf("\n============================================================\n");
                        printf("                     CONTACT FOUND                           \n");
                        printf("============================================================\n");
                        printf(" Name   : %s\n", addressBook->contacts[i].name);
                        printf(" Phone  : %s\n", addressBook->contacts[i].phone);
                        printf(" Email  : %s\n", addressBook->contacts[i].email);
                        printf("============================================================\n");

                        found_phone = 1; // Mark contact as found
                        break;
                    }
                }

                // Display message if no matching phone number exists

                if(found_phone == 0)
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("                 CONTACT NOT FOUND!                          \n");
                    printf("------------------------------------------------------------\n");
                }

                break;
            }

            case 3:
            {
                char search_email[50];
                int found_email = 0;

                printf("\n------------------------------------------------------------\n");
                printf("                   SEARCH BY EMAIL                           \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter email: ");
                scanf(" %49s", search_email);

               // Compare the entered email with stored contacts


                for(int i = 0; i < addressBook->contactCount; i++)
                {
                    if(strcmp(addressBook->contacts[i].email, search_email) == 0)
                    {
                        printf("\n============================================================\n");
                        printf("                     CONTACT FOUND                           \n");
                        printf("============================================================\n");
                        printf(" Name   : %s\n", addressBook->contacts[i].name);
                        printf(" Phone  : %s\n", addressBook->contacts[i].phone);
                        printf(" Email  : %s\n", addressBook->contacts[i].email);
                        printf("============================================================\n");

                        found_email = 1;  // Mark contact as found
                        break;
                    }
                }

                // Display message if no matching email exists

                if(found_email == 0)
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("                 CONTACT NOT FOUND!                          \n");
                    printf("------------------------------------------------------------\n");
                }

                break;
            }

            case 4:
                printf("\n Returning to Main Menu...\n");
                break;

            default:
                printf("\n Invalid choice! Please select between 1 and 4.\n");
        }

    } while(search_choice != 4);
}


void editContact(AddressBook *addressBook)
{
    int edit_choice;
    int updated = 0;  // Track successful updates

    do
    {
        printf("\n");
        printf("============================================================\n");
        printf("                       EDIT CONTACT                         \n");
        printf("============================================================\n");
        printf("  [1]  Edit Name                                             \n");
        printf("  [2]  Edit Phone Number                                     \n");
        printf("  [3]  Edit Email                                            \n");
        printf("  [4]  Back to Main Menu                                     \n");
        printf("------------------------------------------------------------\n");
        printf("  Enter your choice: ");

        if (scanf("%d", &edit_choice) != 1)
        {
            printf("\n Invalid input!\n");

            //  Clear invalid input from buffer
            while (getchar() != '\n');

            return;
        }

        switch (edit_choice)
        {
            case 1:
            {
                char old_name[50], new_name[50], temp[50];
                int count = 0, selected = -1, choice = 1;

                printf("\n------------------------------------------------------------\n");
                printf("                       EDIT NAME                             \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter existing name: ");

                
                scanf(" %49[^\n]", old_name);

                // Count matching contacts
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].name, old_name) == 0)
                        count++;
                }

                if (count == 0)
                {
                    printf("\n Contact not found!\n");
                    break;
                }

                printf("\n Matching Contacts: %d\n", count);
                printf("------------------------------------------------------------\n");

                int n = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].name, old_name) == 0)
                    {
                        printf("\n [%d] Name  : %s\n", ++n, addressBook->contacts[i].name);
                        printf("     Phone : %s\n", addressBook->contacts[i].phone);
                        printf("     Email : %s\n", addressBook->contacts[i].email);
                    }
                }

                if (count > 1)
                {
                    printf("\n Select contact number: ");

                    if (scanf("%d", &choice) != 1)
                    {
                        printf(" Invalid input!\n");

                        // Clear invalid input
                        while (getchar() != '\n');

                        return;
                    }

                    if (choice < 1 || choice > count)
                    {
                        printf(" Invalid selection!\n");
                        break;
                    }
                }

                n = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].name, old_name) == 0)
                    {
                        n++;

                        if (n == choice)
                        {
                            selected = i;
                            break;
                        }
                    }
                }

                // Prevent invalid array access
                if (selected == -1)
                    break;

                printf("\n Enter new name: ");

                // Corrected scanf format specifier
                scanf(" %49[^\n]", new_name);

                strcpy(temp, addressBook->contacts[selected].name);
                strcpy(addressBook->contacts[selected].name, new_name);

                if (name_validation(addressBook, selected))
                {
                    printf("\n============================================================\n");
                    printf("                  NAME UPDATED SUCCESSFULLY!                 \n");
                    printf("============================================================\n");

                    updated = 1;  // CHANGED: Mark successful update
                }
                else
                {
                    strcpy(addressBook->contacts[selected].name, temp);

                    printf("\n------------------------------------------------------------\n");
                    printf("                  INVALID NAME! UPDATE FAILED                \n");
                    printf("------------------------------------------------------------\n");
                }

                break;
            }

            case 2:
            {
                char old_phone[20], new_phone[20], temp[20];
                int count = 0, selected = -1, choice = 1;

                printf("\n------------------------------------------------------------\n");
                printf("                    EDIT PHONE NUMBER                        \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter existing phone number: ");
                scanf(" %19s", old_phone);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].phone, old_phone) == 0)
                        count++;
                }

                if (count == 0)
                {
                    printf("\n Contact not found!\n");
                    break;
                }

                printf("\n Matching Contacts: %d\n", count);
                printf("------------------------------------------------------------\n");

                int n = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].phone, old_phone) == 0)
                    {
                        printf("\n [%d] Name  : %s\n", ++n, addressBook->contacts[i].name);
                        printf("     Phone : %s\n", addressBook->contacts[i].phone);
                        printf("     Email : %s\n", addressBook->contacts[i].email);
                    }
                }

                if (count > 1)
                {
                    printf("\n Select contact number: ");

                    if (scanf("%d", &choice) != 1)
                    {
                        printf(" Invalid input!\n");

                        //  Clear invalid input
                        while (getchar() != '\n');

                        return;
                    }

                    if (choice < 1 || choice > count)
                    {
                        printf(" Invalid selection!\n");
                        break;
                    }
                }

                n = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].phone, old_phone) == 0)
                    {
                        n++;

                        if (n == choice)
                        {
                            selected = i;
                            break;
                        }
                    }
                }

                // Prevent invalid array access
                if (selected == -1)
                    break;

                printf("\n Enter new phone number: ");
                scanf(" %19s", new_phone);

                strcpy(temp, addressBook->contacts[selected].phone);
                strcpy(addressBook->contacts[selected].phone, new_phone);

                if (mobile_validate(addressBook, selected))
                {
                    printf("\n============================================================\n");
                    printf("              PHONE NUMBER UPDATED SUCCESSFULLY!            \n");
                    printf("============================================================\n");

                    updated = 1;  // CHANGED: Mark successful update
                }
                else
                {
                    strcpy(addressBook->contacts[selected].phone, temp);

                    printf("\n------------------------------------------------------------\n");
                    printf("          INVALID OR DUPLICATE NUMBER! UPDATE FAILED         \n");
                    printf("------------------------------------------------------------\n");
                }

                break;
            }

            case 3:
            {
                char old_email[50], new_email[50], temp[50];
                int count = 0, selected = -1, choice = 1;

                printf("\n------------------------------------------------------------\n");
                printf("                       EDIT EMAIL                            \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter existing email: ");
                scanf(" %49s", old_email);

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].email, old_email) == 0)
                        count++;
                }

                if (count == 0)
                {
                    printf("\n Contact not found!\n");
                    break;
                }

                printf("\n Matching Contacts: %d\n", count);
                printf("------------------------------------------------------------\n");

                int n = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].email, old_email) == 0)
                    {
                        printf("\n [%d] Name  : %s\n", ++n, addressBook->contacts[i].name);
                        printf("     Phone : %s\n", addressBook->contacts[i].phone);
                        printf("     Email : %s\n", addressBook->contacts[i].email);
                    }
                }

                if (count > 1)
                {
                    printf("\n Select contact number: ");

                    if (scanf("%d", &choice) != 1)
                    {
                        printf(" Invalid input!\n");

                        //  Clear invalid input
                        while (getchar() != '\n');

                        return;
                    }

                    if (choice < 1 || choice > count)
                    {
                        printf(" Invalid selection!\n");
                        break;
                    }
                }

                n = 0;

                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].email, old_email) == 0)
                    {
                        n++;

                        if (n == choice)
                        {
                            selected = i;
                            break;
                        }
                    }
                }

                // Prevent invalid array access
                if (selected == -1)
                    break;

                printf("\n Enter new email: ");
                scanf(" %49s", new_email);

                strcpy(temp, addressBook->contacts[selected].email);
                strcpy(addressBook->contacts[selected].email, new_email);

                if (email_validate(addressBook, selected))
                {
                    printf("\n============================================================\n");
                    printf("                  EMAIL UPDATED SUCCESSFULLY!                \n");
                    printf("============================================================\n");

                    updated = 1;  // Mark successful update
                }
                else
                {
                    strcpy(addressBook->contacts[selected].email, temp);

                    printf("\n------------------------------------------------------------\n");
                    printf("             INVALID OR DUPLICATE EMAIL! UPDATE FAILED       \n");
                    printf("------------------------------------------------------------\n");
                }

                break;
            }

            case 4:
                printf("\n Returning to Main Menu...\n");
                break;

            default:
                printf("\n Invalid choice! Please select between 1 and 4.\n");
        }

    } while (edit_choice != 4);

    // Save only when at least one edit succeeds
    if (updated)
    {
        saveContactsToFile(addressBook);
        printf("\n Changes saved successfully!\n");
    }
}


void deleteContact(AddressBook *addressBook)
{
    int choice;

    do
    {
        printf("\n");
        printf("============================================================\n");
        printf("                      DELETE CONTACT                         \n");
        printf("============================================================\n");
        printf("  [1]  Delete by Name                                        \n");
        printf("  [2]  Delete by Phone Number                                \n");
        printf("  [3]  Delete by Email                                       \n");
        printf("  [4]  Delete All Contacts                                   \n");
        printf("  [5]  Back to Main Menu                                     \n");
        printf("------------------------------------------------------------\n");
        printf("  Enter your choice: ");

        // Clear invalid input from the input buffer

        if (scanf("%d", &choice) != 1)
        {
            printf("\n Invalid input!\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            choice = 0;
            continue;
        }

        int selected = -1;

        switch (choice)
        {
            case 1:
            {
                char name[50];

                printf("\n------------------------------------------------------------\n");
                printf("                    DELETE BY NAME                           \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter name: ");
                scanf(" %49[^\n]", name);

                // Search contact by name
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].name, name) == 0)
                    {
                        selected = i;
                        break;
                    }
                }

                break;
            }

            case 2:
            {
                char phone[20];

                printf("\n------------------------------------------------------------\n");
                printf("                  DELETE BY PHONE NUMBER                     \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter phone number: ");
                scanf(" %19s", phone);

                // Search contact by phone
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].phone, phone) == 0)
                    {
                        selected = i;
                        break;
                    }
                }

                break;
            }

            case 3:
            {
                char email[50];

                printf("\n------------------------------------------------------------\n");
                printf("                    DELETE BY EMAIL                          \n");
                printf("------------------------------------------------------------\n");
                printf(" Enter email: ");
                scanf(" %49s", email);

                // Search contact by email
                for (int i = 0; i < addressBook->contactCount; i++)
                {
                    if (strcmp(addressBook->contacts[i].email, email) == 0)
                    {
                        selected = i;
                        break;
                    }
                }

                break;
            }

            case 4:
                 printf("\n Are you sure you want to delete all contacts? (y/n): ");

                char confirm;
                scanf(" %c", &confirm);

                if (confirm == 'y' || confirm == 'Y')
                {
                   addressBook->contactCount = 0;

                    saveContactsToFile(addressBook);

                    printf("\n============================================================\n");
                    printf("              ALL CONTACTS DELETED SUCCESSFULLY!             \n");
                    printf("============================================================\n");
                }
                else
                {
                   printf("\n------------------------------------------------------------\n");
                   printf("                    DELETION CANCELLED                       \n");
                   printf("------------------------------------------------------------\n");
                }

            return;
            
            case 5:
            
                printf("\n Returning to Main Menu...\n");
                break;

            default:
                printf("\n Invalid choice! Please select between 1 and 5.\n");
                break;
        }

        // Delete only if a contact was selected
        if (choice >= 1 && choice <= 4)
        {
            if (selected == -1)
            {
                printf("\n------------------------------------------------------------\n");
                printf("                    CONTACT NOT FOUND!                       \n");
                printf("------------------------------------------------------------\n");
            }
            else
            {
                // Display the contact
                printf("\n============================================================\n");
                printf("                     CONTACT FOUND                           \n");
                printf("============================================================\n");

                printf(" Name   : %s\n", addressBook->contacts[selected].name);
                printf(" Phone  : %s\n", addressBook->contacts[selected].phone);
                printf(" Email  : %s\n", addressBook->contacts[selected].email);

                printf("------------------------------------------------------------\n");

                char confirm;

                printf(" Are you sure you want to delete this contact? (y/n): ");
                scanf(" %c", &confirm);

                if (confirm == 'y' || confirm == 'Y')
                {
                    // Shift remaining contacts to the left
                    for (int i = selected; i < addressBook->contactCount - 1; i++)
                    {
                        addressBook->contacts[i] =
                            addressBook->contacts[i + 1];
                    }

                    // Decrease the contact count
                    addressBook->contactCount--;

                    printf("\n============================================================\n");
                    printf("              CONTACT DELETED SUCCESSFULLY!                  \n");
                    printf("============================================================\n");
                }
                else
                {
                    printf("\n------------------------------------------------------------\n");
                    printf("                    DELETION CANCELLED                       \n");
                    printf("------------------------------------------------------------\n");
                }
            }
        }

    } while (choice != 5);

    saveContactsToFile(addressBook);

    printf("\n============================================================\n");
    printf("                 CHANGES SAVED SUCCESSFULLY!                 \n");
    printf("============================================================\n");
}


//------------------------------- Name Validation -----------------------------------


int name_validation(AddressBook *addressBook, int contactCount)
{
    // Calculate the length of the entered name

    int length = strlen(addressBook->contacts[contactCount].name);

    printf("\n");
    printf("------------------------------------------------------------\n");
    printf("                    NAME VALIDATION                          \n");
    printf("------------------------------------------------------------\n");

    // Check whether the name contains at least 3 characters

    if(length < 3)
    {
        printf(" [!] Name must contain at least 3 characters.\n");
        printf("------------------------------------------------------------\n");
        return 0;
    }

    // Check whether the name contains only alphabets and spaces

    for(int i = 0; i < length; i++)
    {
        if(!isalpha(addressBook->contacts[contactCount].name[i]) &&
           addressBook->contacts[contactCount].name[i] != ' ')
        {
            printf(" [!] Invalid name! Please enter a valid name using characters only.\n");
            printf("------------------------------------------------------------\n");
            return 0;
        }
    }

    // Return success if all validation conditions are satisfied

    printf(" ----->>> Name validation successful!\n");
    printf("------------------------------------------------------------\n");

    return 1;
}

//-------------------------------- Mobile Validation ----------------------------------

int mobile_validate(AddressBook *addressBook, int contactCount)
{
    // Calculate the length of the entered mobile number

    int length = strlen(addressBook->contacts[contactCount].phone);

    printf("\n");
    printf("------------------------------------------------------------\n");
    printf("                  MOBILE NUMBER VALIDATION                   \n");
    printf("------------------------------------------------------------\n");

    // Check whether the first digit is between 6 and 9

    if (addressBook->contacts[contactCount].phone[0] < '6' ||
        addressBook->contacts[contactCount].phone[0] > '9')
    {
        printf(" [!] First digit must be between 6 and 9.\n");
        printf("------------------------------------------------------------\n");
        return 0;
    }

    // Check whether the mobile number contains exactly 10 digits

    if (length != 10)
    {
        printf(" [!] Mobile number must contain exactly 10 digits.\n");
        printf("------------------------------------------------------------\n");
        return 0;
    }

    // Check whether all characters are numeric digits

    for (int i = 0; i < length; i++)
    {
        if (addressBook->contacts[contactCount].phone[i] < '0' ||
            addressBook->contacts[contactCount].phone[i] > '9')
        {
            printf(" [!] Only numeric digits are allowed.\n");
            printf("------------------------------------------------------------\n");
            return 0;
        }
    }

    // Check whether the mobile number already exists in the address book

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (i != contactCount && strcmp(addressBook->contacts[i].phone,
                   addressBook->contacts[contactCount].phone) == 0)
        {
            printf(" [!] Mobile number already exists. Enter a unique number.\n");
            printf("------------------------------------------------------------\n");
            return 0;
        }
    }

    // Return success if all validation conditions are satisfied

    printf(" ----->>> Mobile number validation successful!\n");
    printf("------------------------------------------------------------\n");

    return 1;
}

// -------------------------------- Email Validation --------------------------

int email_validate(AddressBook *addressBook, int contactCount)
{
    // Calculate the length of the entered email

    int length = strlen(addressBook->contacts[contactCount].email);
    int lower_count = 0, digit_count = 0;

    printf("\n");
    printf("------------------------------------------------------------\n");
    printf("                    EMAIL VALIDATION                         \n");
    printf("------------------------------------------------------------\n");

    // Check whether the email contains at least one lowercase letter and one digit
    
    for (int i = 0; i < length; i++)
    {
        if (islower((unsigned char)addressBook->contacts[contactCount].email[i]))
        {
            lower_count = 1;
        }

        if (isdigit((unsigned char)addressBook->contacts[contactCount].email[i]))
        {
            digit_count = 1;
        }
    }
    
    // Track whether all email validation conditions are satisfied

    int valid = 1;

    if (lower_count == 0)
    {
        printf(" [!] At least one lowercase letter is required.\n");
        valid = 0;
    }

    if (digit_count == 0)
    {
        printf(" [!] At least one digit is required.\n");
        valid = 0;
    }
    
    // Count the number of '@' symbols in the email

    int at_count = 0;

    for (int i = 0; i < length; i++)
    {
        if (addressBook->contacts[contactCount].email[i] == '@')
        {
            at_count++;
        }
    }

    if (at_count != 1)
    {
        printf(" [!] Exactly one '@' symbol is required.\n");
        valid = 0;
    }

    // Count the number of dots in the email

    int dot_count = 0;

    for (int i = 0; i < length; i++)
    {
        if (addressBook->contacts[contactCount].email[i] == '.')
        {
            dot_count++;
        }
    }

    if (dot_count == 0)
    {
        printf(" [!] At least one dot is required.\n");
        valid = 0;
    }

    // Check whether the email ends with ".com"

    int com = 0;

    if (length >= 4)
    {
        if (addressBook->contacts[contactCount].email[length - 4] == '.' &&
            addressBook->contacts[contactCount].email[length - 3] == 'c' &&
            addressBook->contacts[contactCount].email[length - 2] == 'o' &&
            addressBook->contacts[contactCount].email[length - 1] == 'm')
        {
            com = 1;
        }
    }

    if (com == 0)
    {
        printf(" [!] Email must end with .com.\n");
        valid = 0;
    }

    // Find the positions of '@' and the last dot in the email

    int at_pos = -1;
    int dot_pos = -1;

    for (int i = 0; i < length; i++)
    {
        if (addressBook->contacts[contactCount].email[i] == '@')
        {
            at_pos = i;
        }

        if (addressBook->contacts[contactCount].email[i] == '.')
        {
            dot_pos = i;
        }
    }

    // Check whether the dot appears after the '@' symbol

    if (at_pos == -1 || dot_pos == -1 || dot_pos < at_pos)
    {
        printf(" [!] Dot must appear after the '@' symbol.\n");
        valid = 0;
    }

    // Count the dots that appear after the '@' symbol

    int dot_after_at = 0;

    if (at_pos != -1)
    {
        for (int i = at_pos + 1; i < length; i++)
        {
            if (addressBook->contacts[contactCount].email[i] == '.')
            {
                dot_after_at++;
            }
        }
    }

    if (dot_after_at != 1)
    {
        printf(" [!] Only one dot is allowed after the '@' symbol.\n");
        valid = 0;
    }

    // Display the final validation result
    
    if (valid)
    {
        printf("\n ----->>> Email validation successful!\n");
    }
    else
    {
        printf("\n [!] Email validation failed. Please try again.\n");
    }

    printf("------------------------------------------------------------\n");

    return valid;
}

