#include<stdio.h>
#include<string.h>
#include<ctype.h>
#ifndef CONTACT_H
#define CONTACT_H

typedef struct Contact_data
{
    char name[25];        // contact name
    char number[11];      // phone number (10 digits + '\0')
    char email[30];       // email address
}contacts;

typedef struct AddressBook_Data
{
    contacts contact_details[100]; // array to store contacts
    int contact_count;             // total number of contacts
} AddressBook; 
 
typedef enum Status_info
{ 
    Failure,   // if operation failed
    Success,   // if poperation successful
} Status;


// function declarations
void create_contact(AddressBook *addressbook);                  // add new contact
void list_contacts(AddressBook *addressbook);                   // display all contacts
int search_contacts(AddressBook *addressbook);                  // search contact (returns index)

Status search_name(AddressBook *addressbook,int *index);        // search by name
Status search_number(AddressBook *addressbook,int *index);      // search by number
Status search_email(AddressBook *addressbook,int *index);       // search by email

void edit_contact(AddressBook *addressbook);                    // edit contact details

Status validate_name(char *name);                               // validate name format

Status validate_number(char *number);                           // validate phone number
Status existing_number(AddressBook *addressbook,char *num,int current_index); // check duplicate number

Status validate_email(char *email);                             // validate email format
Status existing_email(AddressBook *addressbook,char *e,int current_index);    // check duplicate email

void delete_contact(AddressBook *addressbook);                  // delete a contact

Status save_contacts(AddressBook*addressbook);                  // save contacts to file
Status load_detail(AddressBook *addressbook);                   // load contacts from file

#endif
// CONTACT_H
// CONTACT_H