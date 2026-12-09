#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    printf("\n");
    printf("============================================================\n");
    printf("                    SAVING CONTACTS                         \n");
    printf("============================================================\n");

    // Open the CSV file in write mode

    FILE *file = fopen("contacts.csv", "w");

    // Check whether the file was opened successfully

    if (file == NULL)
    {
        printf("\n [!] Error opening file for writing.\n");
        printf("============================================================\n");
        return;
    }

    // Write the column headers into the CSV file

    fprintf(file, "Name,Phone,Email\n");

    // Write all contact details into the CSV file

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(file, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }

    // Close the file after writing

    fclose(file);
    
    printf("\n ----->>> Contacts saved successfully!\n");
    printf(" File          : contacts.csv\n");
    printf(" Total Contacts: %d\n", addressBook->contactCount);
    printf("============================================================\n");
}

void loadContactsFromFile(AddressBook *addressBook)
{
    printf("\n");
    printf("============================================================\n");
    printf("                    LOADING CONTACTS                        \n");
    printf("============================================================\n");

    // Open the CSV file in read mode

    FILE *file = fopen("contacts.csv", "r");

    // Check whether the file was opened successfully

    if (file == NULL)
    {
        printf("\n [!] Error opening file for reading.\n");
        printf("============================================================\n");
        return;
    }

    // Reset the contact count before loading contacts
    addressBook->contactCount = 0;

    // Read and skip the CSV header line

    char header[100];
    fgets(header, sizeof(header), file);
    
    // Read contact details from the file until EOF or MAX_CONTACTS is reached

    while (addressBook->contactCount < MAX_CONTACTS &&
           fscanf(file, "%49[^,],%19[^,],%49[^\n]\n",
                  addressBook->contacts[addressBook->contactCount].name,
                  addressBook->contacts[addressBook->contactCount].phone,
                  addressBook->contacts[addressBook->contactCount].email) == 3)
    {
        // Increment the count after successfully loading a contact

        addressBook->contactCount++;
    }
    
    // Close the file after reading
    
    fclose(file);

    printf("\n ----->>> Contacts loaded successfully!\n");
    printf(" File          : contacts.csv\n");
    printf(" Total Contacts: %d\n", addressBook->contactCount);
    printf("============================================================\n");
}