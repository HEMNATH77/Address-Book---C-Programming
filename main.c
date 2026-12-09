#include <stdio.h>
#include "contact.h"

void displayMenu()
{
    // -------------------------------- Display Main Menu ----------------------------------


    printf("\n");
    printf("====================================================\n");
    printf("                  ADDRESS BOOK                     \n");
    printf("====================================================\n");

    printf("\n");
    printf("                   MAIN MENU                         \n");
    printf("----------------------------------------------------\n");
    printf("  [1]  Create Contact                               \n");
    printf("  [2]  Search Contact                               \n");
    printf("  [3]  Edit Contact                                 \n");
    printf("  [4]  Delete Contact                               \n");
    printf("  [5]  List All Contacts                            \n");
    printf("  [6]  Save and Exit                                \n");
    printf("----------------------------------------------------\n");
    printf("  Enter your choice: ");
}

int main()
{
    int choice;
    AddressBook addressBook;

    // Initialize the address book structure

    initialize(&addressBook);

    // Display the menu repeatedly until the user chooses to exit

    do
    {
        displayMenu();

        // Check whether the user entered a valid integer

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            // Clear invalid input from the input buffer

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            choice = 0;
            continue;
        }

        printf("\n");

        // Execute the operation based on the user's choice

        switch (choice)
        {
            case 1:
                
                createContact(&addressBook);
                break;

            case 2:
               
                searchContact(&addressBook);
                break;

            case 3:
                
                editContact(&addressBook);
                break;

            case 4:
                
                deleteContact(&addressBook);
                break;

            case 5:
                
                listContacts(&addressBook, 0);
                break;

            case 6:
                

                // Save all contact details before exiting 

                saveContactsToFile(&addressBook);

                printf("\n");
                printf("          Contact Details Saved Successfully!          \n");
                printf("                  Thank You!!!                         \n");
                printf("====================================================\n");
                break;

            default:
            // Handle choices outside the available menu options
                printf("------------------->>> Alert <<<------------------------------\n");
                printf(" Invalid choice! Please select between 1 and 6.\n");
                printf("----------------------------------------------------\n");
        }

    } while (choice != 6);  // Continue until the user selects Save and Exit

    return 0;
}

