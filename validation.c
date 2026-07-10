#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#include "contact.h"

Status validate_name(char *name)
{
    for(int i=0;name[i]!='\0';i++)     // loop through each character
    {
        if(!isalpha(name[i]) && name[i]!=' ')  // check if not alphabet or space
        {
            printf(RED"Name should contain only alphabets and space!!!\n"RESET); // error message
            return Failure;            // if invalid name
        }
    }
    return Success;                    // if valid name
}

Status validate_number(char *number)
{
    for(int j=0;number[j]!='\0';j++)        // check each character
    {
        if(!isdigit(number[j]))             // ensure only digits
        {
            printf(RED"it must contain numbers only!!!\n"RESET); // error message
            return Failure;                 // invalid number
        }
    }

    if(strlen(number)!=10)                  // check length = 10 digits
    {
        printf(RED"Number should be of 10 digits!!!\n"RESET); // error message
        return Failure;
    }
     
    if(number[0]<'6' || number[0]>'9')      // check starting digit (6–9)
    {
        printf(RED"It should start between '6 to 9' !!!\n"RESET); // error message
        return Failure;
    }
    return Success;                         // valid number
}
Status existing_number(AddressBook *addressbook,char *num,int current_index)
{
    for(int i=0;i<addressbook->contact_count;i++)   // loop through all contacts
    {
        if(i == current_index)                     // skip current contact (for edit case)
            continue;

        if(strcmp(addressbook->contact_details[i].number,num)==0) // check duplicate number
        {
            printf(RED"Number already exist!!!\n"RESET); // error message
            return Failure;                     // duplicate found
        }
    }
    return Success;                             // no duplicate
} 
Status validate_email(char *email)
{
    for(int k=0;email[k]!='\0';k++)        // check each character
    {
        if(isalpha(email[k]) && !islower(email[k])) // only lowercase letters allowed
        {
            printf(RED"It should contain only lower case letter!!!\n"RESET);
            return Failure;
        }
    }

    char *at=strchr(email,'@');            // find '@'
    char *dotcom=strstr(email,".com");     // find ".com"
    char *ptr = at + 1;                   // pointer after '@'

    if(!at)                                // check '@' exists
    {
        printf(RED"It must contain '@'!!!\n"RESET);
        return Failure;
    }

    int i=0,count=0;
    while(email[i])                        // count '@'
    {
        if(email[i]=='@')
        {
            count++;
        }
        i++;
    }

    if(count!=1)                           // only one '@' allowed
    {
        printf(RED"It must contain only one '@'!!!\n"RESET);
        return Failure;
    }

    if(!dotcom || strcmp(dotcom,".com")!=0) // must end with ".com"
    {
        printf(RED"It must contain single '.com' and it must end with '.com'!!!\n"RESET);
        return Failure;
    }

    if(at==email)                          // no characters before '@'
    {
        printf(RED"It must contain alphanum before '@'!!!\n"RESET);
        return Failure;
    }

    if(ptr==dotcom)                        // no domain between '@' and ".com"
    {
        printf(RED"It must contain domain name after '@' and before '.com'!!!\n"RESET);
        return Failure;
    }

    while(ptr < dotcom)                    // check domain part
    {
        if(!isalpha(*ptr))                 // only alphabets allowed
        {
            printf(RED"It must contain only domain name between '@' and '.com'!!!\n"RESET);
            return Failure;
        }
        ptr++;
    }

    return Success;                        // valid email
}
Status existing_email(AddressBook *addressbook,char *e,int current_index)
{
    for(int i=0;i<addressbook->contact_count;i++)   // loop through all contacts
    {
        if(i == current_index)                     // skip current contact (for edit case)
            continue;

        if(strcmp(addressbook->contact_details[i].email,e)==0) // check duplicate email
        {
            printf(RED"email id already exist !!!\n"RESET); // error message
            return Failure;                     // duplicate found
        }
    }
    return Success;                             // no duplicate
}