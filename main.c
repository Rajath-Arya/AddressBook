/*
Name: Rajath H M

Project Name : Address Book Management System in C

Date: 08/04/2026

Batch Name:26001B

Description:

This project is a console-based Address Book Management System developed in the C programming language. 
It allows users to efficiently manage contact details such as name, phone number, and email.

The system supports the following functionalities:

Add new contacts with validation for name, phone number, and email
Search contacts by name, number, or email with duplicate handling
Edit existing contact details with validation checks
Delete contacts safely with confirmation
Display all stored contacts in a formatted structure
Save contacts to a file and load them on program start (file handling)
*/

#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#include "contact.h"

int main()
{
     int option;                              // stores user menu choice
    AddressBook addressbook;                  // structure for storing contacts
    addressbook.contact_count = 0;            // initialize contact count

    load_detail(&addressbook);                // load contacts from file

    //Menu list
    do{
    printf(BLUE"\n+==============================================================+\n"RESET);  
    printf(BLUE "|" RESET "                      "YELLOW "Address Book Menu" RESET"                       "BLUE "|\n" RESET); // title
    printf(BLUE"+==============================================================+\n"RESET);
    printf(BLUE"| 1. Add Contact                                               |\n"RESET);
    printf(BLUE"| 2. Search Contact                                            |\n"RESET);
    printf(BLUE"| 3. Edit Contact                                              |\n"RESET);
    printf(BLUE"| 4. Delete Contact                                            |\n"RESET);
    printf(BLUE"| 5. Display Contact                                           |\n"RESET);
    printf(BLUE"| 6. Save Contact                                              |\n"RESET);
    printf(BLUE"| 7. Exit                                                      |\n"RESET);
    printf(BLUE"| 8. Exit without saving                                       |\n"RESET);
    printf(BLUE"+==============================================================+\n\n"RESET);

    printf("Enter the option : ");              // ask user input

        if(scanf(" %d",&option)!=1){           // check valid integer input
            printf(RED"\nInvalid option !!!\n"RESET);
            while(getchar()!='\n');           // clear input buffer
            continue;                         // restart loop
        }

        while(getchar()!='\n');               // remove leftover input
        printf("\n");

        switch (option) 
        {
        case 1:
        {
            create_contact(&addressbook);     // add new contact
            break;
        }

        case 2:
        {
            search_contacts(&addressbook);    // search contact
            break;
        }

        case 3:
        {
            edit_contact(&addressbook);       // edit existing contact
            break;
        }

        case 4:
        {
            delete_contact(&addressbook);     // delete contact
            break;
        } 

        case 5:
        {
            list_contacts(&addressbook);      // display all contacts
            break;
        }

        case 6:
            printf("Saving contacts\n");      
            save_contacts(&addressbook);      // save to file
            break;

        case 7:
            printf(GREEN"Saving and Exiting........\n"RESET);
            save_contacts(&addressbook);      // save before exit
            return 0;       // terminate program

        case 8:
            printf(GREEN"Exited without saving.....\n"RESET);
            return 0;

        default:
            printf(RED"Invalid option \n"RESET); // invalid choice
            break;
        }

        printf("\n");                         

    }while(option<8);                         // loop until exit selected
    
    return 0;                                 // program end
}
 