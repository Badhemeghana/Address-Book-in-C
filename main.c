/*
NAME : B.MEGHANA
START DATE:19-11-2026 TO END DATE:03-12-2026
PROJECT NAME:ADDRESS BOOK
PROJECT DESCRIPTION: Developed a menu-driven Address Book application using C to manage contacts with Create,Search,Edit,Delete,and Sort functionalities. Implemented input validation,duplicate checking,string manipulation,and CSV file handling for data storage and retrieval.
Technologies: C, Structures, Pointers, Arrays, Strings, Functions, File Handling.
*/


#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
	AddressBook addressBook;
	addressBook.contactCount = 0;
	load_contact_to_file(&addressBook);


    do {
        printf(BLUE "\nAddress Book Menu:\n" RESET);
        printf(BLUE "1. Create contact\n" RESET);
        printf(BLUE "2. Search contact\n" RESET);
        printf(BLUE "3. Edit contact\n" RESET);
        printf(BLUE "4. Delete contact\n" RESET);
        printf(BLUE "5. List all contacts\n" RESET);
        printf(BLUE "6. Exit\n" RESET);
		printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1)
		{
			printf(RED "Invalid choice. Enter a number.\n" RESET);
		   	while(getchar() != '\n');
		   	continue;
		}
		if(choice < 1 || choice > 6)
		{
			printf(RED "Invalid choice. Enter again.\n" RESET);
		   	continue;
		}
        
        switch (choice) {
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
                printf(BLUE "Select sort criteria:\n" RESET);
                printf(BLUE "1. Sort by name\n" RESET);
                printf(BLUE "2. Sort by phone\n" RESET);
                printf(BLUE "3. Sort by email\n" RESET);
                printf(BLUE "Enter your choice: " RESET);
                int sortChoice;
                scanf("%d", &sortChoice);
                listContacts(&addressBook, sortChoice);
                break;
		    case 6:
                printf("Exiting...\n");
                break;
            default:
                printf(RED "Invalid choice. Please try again.\n" RESET);
        }
    } while (choice != 6);
    save_contact_to_file(&addressBook);
       return 0;
}
