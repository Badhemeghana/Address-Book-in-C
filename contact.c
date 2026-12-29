#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"


void listContacts(AddressBook *addressBook, int sortChoice)
{
    int i, j;
    Contact temp;

    for(i = 0; i < addressBook->contactCount - 1; i++)
    {
        for(j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            if(sortChoice == 1)
            {
                if(strcmp(addressBook->contacts[j].name,
                          addressBook->contacts[j + 1].name) > 0)
                {
                    temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }

            else if(sortChoice == 2)
            {
                if(strcmp(addressBook->contacts[j].phone,
                          addressBook->contacts[j + 1].phone) > 0)
                {
                    temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }

            else if(sortChoice == 3)
            {
                if(strcmp(addressBook->contacts[j].email,
                          addressBook->contacts[j + 1].email) > 0)
                {
                    temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
        }
    }

    printf("\nAddress Book Contacts:\n");

    for(i = 0; i < addressBook->contactCount; i++)
    {
        printf("\nContact %d\n", i + 1);
        printf("Name: %s\n", addressBook->contacts[i].name);
        printf("Mobile: %s\n", addressBook->contacts[i].phone);
        printf("Email: %s\n", addressBook->contacts[i].email);
    }


   
    // Sort contacts based on the chosen criteria
}

void createContact(AddressBook *addressBook)
{
    int i, flag, duplicate, atCount, comCount;

    char contact_name[50];
    char contact_phone[11];
    char contact_email[50];

    /* Enter name */
    do
    {
        flag = 1;

        printf(BLUE "Enter name: " RESET);
        scanf(" %[^\n]", contact_name);

        for(i = 0; contact_name[i] != '\0'; i++)
        {
            if(isalpha(contact_name[i]) || contact_name[i] == ' ')
            {
                continue;
            }
            else
            {
                flag = 0;
                break;
            }
        }

        if(flag == 0)
        {
            printf(RED "Invalid name.Enter name again.\n" RESET);
        }

    } while(flag == 0);


    /* Enter mobile number */
    do
    {
        flag = 1;

        printf(BLUE "Enter mobile number: " RESET);
        scanf(" %[^\n]", contact_phone);

        if(strlen(contact_phone) != 10 || contact_phone[0] < '6' || contact_phone[0] > '9')
        {
            flag = 0;
        }

        for(i = 0; contact_phone[i] != '\0'; i++)
        {
            if(contact_phone[i] < '0' || contact_phone[i] > '9')
            {
                flag = 0;
                break;
            }
        }

        duplicate = 0;

        for(i = 0; i < addressBook->contactCount; i++)
        {
            if(strcmp(addressBook->contacts[i].phone, contact_phone) == 0)
            {
                duplicate = 1;
                break;
            }
        }

        if(duplicate == 1)
        {
            flag = 0;
        }

        if(flag == 0)
        {
            if(duplicate == 1)
                printf(YELLOW "Mobile number already exists. Enter again.\n" RESET);
            else
                printf(RED "Invalid mobile number. Enter again.\n" RESET);
        }

    } while(flag == 0);


    /* Enter email */
    do
    {
        flag = 1;

        printf(BLUE "Enter email: " RESET);
        scanf(" %[^\n]", contact_email);

        atCount = 0;
        comCount = 0;

        for(i = 0; contact_email[i] != '\0'; i++)
        {
            if(contact_email[i] == '@')
            {
                atCount++;
            }

            if(strncmp(&contact_email[i], ".com", 4) == 0)
            {
                comCount++;
            }
        }
	   char *comPosition;

       comPosition = strstr(contact_email, ".com");

       if(comPosition != NULL)
       {
		   if(comPosition[4] != '\0')
       {
           flag = 0;
       }
       }
       else
       {
		   flag = 0;
       }

        if(atCount != 1 || comCount != 1)
        {
            flag = 0;
        }

        for(i = 0; contact_email[i] != '\0'; i++)
        {
            if(isupper(contact_email[i]))
            {
                flag = 0;
                break;
            }
        }

        duplicate = 0;

        if(flag == 1)
        {
            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, contact_email) == 0)
                {
                    duplicate = 1;
                    break;
                }
            }
        }

        if(duplicate == 1)
        {
            flag = 0;
        }

        if(flag == 0)
        {
            if(duplicate == 1)
                printf(YELLOW "Email already exists.Enter again.\n" RESET);
            else
                printf(RED "Invalid email.Enter again.\n" RESET);
        }

    } while(flag == 0);


    /* Store details in structure */

    strcpy(addressBook->contacts[i].name, contact_name);
    strcpy(addressBook->contacts[i].phone, contact_phone);
    strcpy(addressBook->contacts[i].email, contact_email);

    addressBook->contactCount++;

    printf(GREEN "Contact created successfully.\n" RESET);
    printf(BLUE "Count = %d\n" RESET, addressBook->contactCount);

}

int searchContact(AddressBook *addressBook)
{
    int choice, i;
    int Count = 0, index, select;

    char searchName[50];
    char searchPhone[11];
    char searchEmail[50];

    printf(BLUE "\nSearch Contact\n" RESET);
    printf(BLUE "1. Search by name\n" RESET);
    printf(BLUE "2. Search by mobile number\n" RESET);
    printf(BLUE "3. Search by email\n" RESET);
    printf(BLUE "4. Exit\n" RESET);


	printf("Enter your choice: ");

    if(scanf("%d", &choice) != 1)
    {
		printf(BLUE "Invalid choice.\n" RESET);

        while(getchar() != '\n');

        return -1;
    }

    switch(choice)
    {
        case 1:
            printf(BLUE "Enter name to search: " RESET);
            scanf(" %[^\n]", searchName);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcasestr(addressBook->contacts[i].name, searchName) != NULL)
                {
                    Count++;

                    printf("\n%d.\n", Count);
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Mobile: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                }
            }
            break;

        case 2:
            printf(BLUE "Enter mobile number to search: " RESET);
            scanf(" %[^\n]", searchPhone);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].phone, searchPhone) != NULL)
                {
                    Count++;

                    printf("\n%d.\n", Count);
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Mobile: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                }
            }
            break;

        case 3:
            printf(BLUE "Enter email to search: " RESET);
            scanf(" %[^\n]", searchEmail);

            for(i = 0; i < addressBook->contactCount; i++)
            {
                if(strcmp(addressBook->contacts[i].email, searchEmail) == 0)
                {
                    Count++;

                    printf("\n%d.\n", Count);
                    printf("Name: %s\n", addressBook->contacts[i].name);
                    printf("Mobile: %s\n", addressBook->contacts[i].phone);
                    printf("Email: %s\n", addressBook->contacts[i].email);
                }
            }
            break;

        case 4:
            return -1;

        default:
            printf(RED "Invalid choice.\n" RESET);
            return -1;
    }

    if(Count == 0)
    {
        printf(YELLOW "Contact not found.\n" RESET);
        return -1;
    }

    if(Count == 1)
    {
        select = 1;
    }
    else
    {
        printf("\nEnter the serial number: ");
        scanf("%d", &select);
    }

    if(select < 1 || select > Count)
    {
        printf(RED "Invalid selection.\n" RESET);
        return -1;
    }

    index = 0;

    for(i = 0; i < addressBook->contactCount; i++)
    {
        if((choice == 1 && strcasestr(addressBook->contacts[i].name, searchName) != NULL) ||
           (choice == 2 && strstr(addressBook->contacts[i].phone, searchPhone) != NULL) ||
           (choice == 3 && strcmp(addressBook->contacts[i].email, searchEmail) == 0))
        {
            index++;

            if(index == select)
            {
				printf("\nSelected Contact Details:\n");
				printf("Name: %s\n", addressBook->contacts[i].name);
				printf("Mobile: %s\n", addressBook->contacts[i].phone);
				printf("Email: %s\n", addressBook->contacts[i].email);

                return i;
            }
        }
    }

    return -1;
}

void editContact(AddressBook *addressBook)
{
    int index, choice, i, flag, duplicate;
    int atCount, comCount;

    char name[50];
    char phone[11];
    char email[50];

    // STEP 1: Call the search function

    index = searchContact(addressBook);

    if(index == -1)
    {
        return;
    }

    // STEP 2: Display the edit menu

    printf("\nContact Details:\n");
    printf("Name: %s\n", addressBook->contacts[index].name);
    printf("Mobile: %s\n", addressBook->contacts[index].phone);
    printf("Email: %s\n", addressBook->contacts[index].email);

    do
    {
        printf(BLUE "\nWhat do you want to edit?\n" RESET);
        printf(BLUE "1. Name\n" RESET);
        printf(BLUE "2. Mobile Number\n" RESET);
        printf(BLUE "3. Email\n" RESET);
        printf(BLUE "4. Exit\n" RESET);

        printf("Enter your choice: ");
        scanf("%d", &choice);
       
        switch(choice)
        {
            // STEP 3: Edit name

            case 1:
                do
                {
                    flag = 1;

                    printf(BLUE "Enter new name: " RESET);
                    scanf(" %[^\n]", name);

                    for(i = 0; name[i] != '\0'; i++)
                    {
                        if(isalpha(name[i]) || name[i] == ' ')
                        {
                            continue;
                        }
                        else
                        {
                            flag = 0;
                            break;
                        }
                    }

                    if(flag == 0)
                    {
                        printf(RED "Invalid name. Enter again.\n" RESET);
                    }

                } while(flag == 0);

                strcpy(addressBook->contacts[index].name, name);

                printf(GREEN "Name updated successfully.\n" RESET);
                break;


            // STEP 4: Edit mobile number

            case 2:
                do
                {
                    flag = 1;

                    printf(BLUE "Enter new mobile number: " RESET);
                    scanf(" %[^\n]", phone);

                    if(strlen(phone) != 10 || phone[0] == '0')
                    {
                        flag = 0;
                    }

                    for(i = 0; phone[i] != '\0'; i++)
                    {
                        if(phone[i] < '0' || phone[i] > '9')
                        {
                            flag = 0;
                            break;
                        }
                    }

                    duplicate = 0;

                    for(i = 0; i < addressBook->contactCount; i++)
                    {
                        if(i != index &&
                           strcmp(addressBook->contacts[i].phone, phone) == 0)
                        {
                            duplicate = 1;
                            break;
                        }
                    }

                    if(duplicate == 1)
                    {
                        flag = 0;
                    }

                    if(flag == 0)
                    {
                        if(duplicate == 1)
                            printf(YELLOW "Mobile number already exists. Enter again.\n" RESET);
                        else
                            printf(RED "Invalid mobile number. Enter again.\n" RESET);
                    }

                } while(flag == 0);

                strcpy(addressBook->contacts[index].phone, phone);

                printf(GREEN "Mobile number updated successfully.\n" RESET);
                break;


            // STEP 5: Edit email

            case 3:
                do
                {
                    flag = 1;

                    printf(BLUE "Enter new email: " RESET);
                    scanf(" %[^\n]", email);

                    atCount = 0;
                    comCount = 0;

                    for(i = 0; email[i] != '\0'; i++)
                    {
                        if(email[i] == '@')
                        {
                            atCount++;
                        }

                        if(strncmp(&email[i], ".com", 4) == 0)
                        {
						   	comCount++;
                        }
                    }
					char *comPosition;

                    comPosition = strstr(email, ".com");

                    if(comPosition != NULL)
                    {
						if(comPosition[4] != '\0')
                        {
							flag = 0;
						}
					}
                    else
					{
					   	flag = 0;
					}

                    if(atCount != 1 || comCount != 1)
                    {
                        flag = 0;
                    }

                    for(i = 0; email[i] != '\0'; i++)
                    {
                        if(isupper(email[i]))
                        {
                            flag = 0;
                            break;
                        }
                    }

                    duplicate = 0;

                    if(flag == 1)
                    {
                        for(i = 0; i < addressBook->contactCount; i++)
                        {
                            if(i != index &&
                               strcmp(addressBook->contacts[i].email, email) == 0)
                            {
                                duplicate = 1;
                                break;
                            }
                        }
                    }

                    if(duplicate == 1)
                    {
                        flag = 0;
                    }

                    if(flag == 0)
                    {
                        if(duplicate == 1)
                            printf(YELLOW "Email already exists. Enter again.\n" RESET);
                        else
                            printf(RED "Invalid email. Enter again.\n" RESET);
                    }

                } while(flag == 0);

                strcpy(addressBook->contacts[index].email, email);

                printf(GREEN "Email updated successfully.\n" RESET);
                break;


            // STEP 6: Exit

            case 4:
                printf(BLUE "Exiting edit menu.\n" RESET);
                break;


            default:
                printf(RED "Invalid choice. Try again.\n" RESET);
        }

        if(choice >= 1 && choice <= 3)
        {
            printf(GREEN "\nUpdated Contact Details:\n" RESET);
            printf("Name: %s\n", addressBook->contacts[index].name);
            printf("Mobile: %s\n", addressBook->contacts[index].phone);
            printf("Email: %s\n", addressBook->contacts[index].email);
        }

    } while(choice != 4);
}

void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    int index, i;
    index = searchContact(addressBook);

    if(index == -1)
    {
        return;
    }
    printf(RED "\nContact to be deleted:\n" RESET);
    printf("Name: %s\n", addressBook->contacts[index].name);
    printf("Mobile: %s\n", addressBook->contacts[index].phone);
    printf("Email: %s\n", addressBook->contacts[index].email);

    for(i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;

    printf(GREEN "\nContact deleted successfully.\n" RESET);
	printf("Count = %d\n", addressBook->contactCount);
}

void save_contact_to_file(AddressBook *addressBook)
{
	FILE *fptr = fopen("database.csv","w");
	if(fptr == NULL)
	{
		printf(RED "file doesn't exists\n" RESET);
		return;
	}
	for(int i = 0; i < addressBook->contactCount; i++)
	{
		fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
	}
	fclose(fptr);
}

void load_contact_to_file(AddressBook *addressBook)
{
	FILE *fptr = fopen("database.csv", "r");
	if(fptr == NULL)
	{
		return;
	}
	while(fscanf(fptr, "%[^,],%[^,],%[^,\n]\n",addressBook->contacts[addressBook->contactCount].name, addressBook->contacts[addressBook->contactCount].phone, addressBook->contacts[addressBook->contactCount].email) != EOF)
	{
		addressBook->contactCount++;
	}
//	addressBook->contactCount = contactCount;
	fclose(fptr);
}

   
