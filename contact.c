#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define RESET "\033[0m"
#include "contact.h"

void create_contact(AddressBook *addressbook)
{
    char ch;                                      // choice to continue adding

    do
    {
        int i= addressbook->contact_count;        // index for new contact

        do
        {
            printf("Enter name : ");
            scanf(" %[^\n]",addressbook->contact_details[i].name); // read name
        }while(validate_name(addressbook->contact_details[i].name)==Failure); // validate name

        do
        {
            printf("Enter phone number : ");
            scanf(" %[^\n]",addressbook->contact_details[i].number); // read number
        }while(validate_number(addressbook->contact_details[i].number)==Failure || 
               existing_number(addressbook,addressbook->contact_details[i].number,-1)==Failure); // validate + check duplicate
        
        do
        {
            printf("Enter email id : ");
            scanf(" %[^\n]",addressbook->contact_details[i].email); // read email
        }while(validate_email(addressbook->contact_details[i].email)==Failure || 
               existing_email(addressbook,addressbook->contact_details[i].email,-1)==Failure); // validate + check duplicate

        printf("\n");

        addressbook->contact_count ++;            // increment contact count
        
        printf(MAGENTA"Do you want to create more contact : Enter (Y/N) : "RESET);
        scanf(" %c",&ch);                         // user choice

    }while(ch=='y' || ch=='Y');                  // repeat if yes

    if(ch=='n' || ch=='N')
    {
        printf(GREEN"\nContact Added Successfully :) \n"RESET); // success message
    }
}

void list_contacts(AddressBook *addressbook)
{
    if(addressbook->contact_count==0)          // check if no contacts
    {
        printf(RED"NO CONTACT FOUND !!!\n"RESET);
        return ;                               // exit function
    }

    printf(YELLOW"List Contacts:\n\n"RESET);   // heading

    printf("%-5s%-20s%-20s%-30s\n","NO","NAME:","PHONE NO:","EMAIL:"); 
    printf("%-5s%-20s%-20s%-30s\n","--","----", "--------", "-----");  

    for(int i=0;i<addressbook->contact_count;i++) // loop through contacts
    {
        printf("%-5d%-20s%-20s%-30s",i+1,     // print contact details
            addressbook->contact_details[i].name,
            addressbook->contact_details[i].number,
            addressbook->contact_details[i].email);

        printf("\n");                         // new line
    }
}
int search_contacts(AddressBook *addressbook)
{
    int option;                    // menu choice
    int index=-1;                 // stores found contact index

    do{
       printf(BLUE "+----------------------------------+\n" RESET); 
        printf(BLUE "|" RESET "        "YELLOW "Search Contacts" RESET"           "BLUE "|\n" RESET); // title
        printf(BLUE "+----------------------------------+\n" RESET);
        printf(BLUE "| 1. Search by Name                |\n" RESET);
        printf(BLUE "| 2. Search by number              |\n" RESET);
        printf(BLUE "| 3. Search by Mail                |\n" RESET);
        printf(BLUE "| 4. Return to Main Menu           |\n" RESET);
        printf(BLUE "+----------------------------------+\n\n" RESET);

        printf("Enter the option : ");   // take user input

        if(scanf(" %d",&option)!=1){     // validate input
            printf(RED"\nInvalid option !!!\n"RESET);
            while(getchar()!='\n');      // clear buffer
            continue;
        }

        while(getchar()!='\n');          // remove extra input
        printf("\n");

        switch(option)
        {
            case 1:
            search_name(addressbook,&index);   // function call for search by name
            break;

            case 2:
            search_number(addressbook,&index); // function call for search by number
            break;

            case 3:
            search_email(addressbook,&index);  // function call for search by email
            break;

            case 4:
            printf(GREEN"Returning to main menu....\n"RESET); // exit message
            break;

            default:
            printf(RED"Invalid option\n"RESET); // invalid choice
            break;
        }

    }while(option<4);               // repeat until option 4

    return index;                   // return found index (-1 if not found)
}

Status search_name(AddressBook *addressbook, int *index)
{
    char name[25];                 // store input name
    int found[100];                // store matched indices
    int count = 0;                // number of matches
    
    do
    {
        printf("Enter name for search : ");
        scanf(" %[^\n]", name);   // read name
    } while (validate_name(name) == Failure); // validate input

    printf("\n");

    for (int i = 0; i < addressbook->contact_count; i++) // search all contacts
    {
        if (strcasecmp(name, addressbook->contact_details[i].name) == 0) // case-insensitive match
        {
            found[count] = i;   // store index
            count++;
        }
    }

    if (count == 0)             // no match found
    {
        printf(RED "Contact not found !!!\n\n" RESET);
        return Failure;
    }

    if (count == 1)             // single match
    {
        *index = found[0];      // assign index

        printf(YELLOW"Details:\n"RESET);
        printf("Name : %s\nNumber : %s\nEmail : %s\n\n",
               addressbook->contact_details[*index].name,
               addressbook->contact_details[*index].number,
               addressbook->contact_details[*index].email);

        return Success;
    }

    printf(MAGENTA"Multiple contacts found:\n\n"RESET); // multiple matches
    printf("%-5s %-20s %-15s %-30s\n", "No", "Name", "Phone", "Email");

    for (int i = 0; i < count; i++)  // display all matches
    {
        int idx = found[i];
        printf("%-5d %-20s %-15s %-30s\n",
               i + 1,
               addressbook->contact_details[idx].name,
               addressbook->contact_details[idx].number,
               addressbook->contact_details[idx].email);
    }

    int choice;                  // user choice (email/number)
    int selected = -1;           // selected contact index

    do
    {
        printf(MAGENTA"\nSelect unique number or email from above listed contacts :\n\n"RESET);
        printf("1. Email\n2. Number\n\n");

        printf("Enter choice: ");
        if(scanf(" %d",&choice)!=1){   // validate input
            printf(RED"\nInvalid option !!!\n"RESET);
            while(getchar()!='\n');    // clear buffer
            continue;
        }

        while(getchar()!='\n');        // clear extra input
        printf("\n");

        if (choice == 1)
        {
            char email[30];           // input email

            do
            {
                do
                {
                    printf("Enter email id : ");
                    scanf(" %[^\n]",email);   // read email
                }while(validate_email(email)==Failure); // validate email

                for (int i = 0; i < count; i++) // search in found list
                {
                    int idx = found[i];
                    if (strcmp(email, addressbook->contact_details[idx].email) == 0)
                    {
                        selected = idx;       // match found
                        break;
                    }
                }

                if (selected == -1)           // not in list
                {
                    printf(RED "email must be in above listed duplicate contacts!!!\n" RESET);
                    printf(RED"Try again!!!\n\n"RESET);
                }

            } while (selected == -1);
        }

        else if (choice == 2)
        {
            char number[15];         // input number

            do
            {
                do
                {
                    printf("Enter phone number : ");
                    scanf(" %[^\n]",number); // read number
                }while(validate_number(number)==Failure ); // validate number

                for (int i = 0; i < count; i++) // search in found list
                {
                    int idx = found[i];
                    if (strcmp(number, addressbook->contact_details[idx].number) == 0)
                    {
                        selected = idx;     // match found
                        break;
                    }
                }

                if (selected == -1)         // not in list
                {
                    printf(RED "number must be in the above listed duplicate contacts!!! \n" RESET);
                    printf(RED"Try again!!!\n\n"RESET);
                }

            } while (selected == -1);
        }

        else
        {
            printf(RED "Invalid choice! Try again.\n" RESET); // wrong option
        }

    } while (selected == -1);   // repeat until valid selection

    *index = selected;          // store selected index

    printf(YELLOW"\nSelected Contact:\n"RESET);
    printf("Name : %s\nNumber : %s\nEmail : %s\n\n",
           addressbook->contact_details[*index].name,
           addressbook->contact_details[*index].number,
           addressbook->contact_details[*index].email);

    return Success;             // success
}
Status search_number(AddressBook *addressbook,int *index)
{
    char number[11];                     // store input number

    do{
        printf("Enter number for search : ");
        scanf(" %[^\n]",number);         // read number
    }while(validate_number(number)==Failure); // validate input

    printf("\n");

    for(int i=0;i<addressbook->contact_count;i++) // search all contacts
    {
        if(strcmp(number,addressbook->contact_details[i].number)==0) // match found
        {
            printf(YELLOW"Details:\n"RESET);
            printf("Name : %s\nNumber : %s\nEmai : %s\n\n",
                addressbook->contact_details[i].name,
                addressbook->contact_details[i].number,
                addressbook->contact_details[i].email);

            *index=i;                   // store index
            return Success;             // success
        }
    }
    
    printf(RED"Contact not found !!!\n"RESET); // no match
    return Failure;
}
Status search_email(AddressBook *addressbook,int *index)
{
    char email[30];                    // store input email

    do
    {
        printf("Enter email for search : ");
        scanf(" %[^\n]",email);        // read email
    }while(validate_email(email)==Failure); // validate input

    printf("\n");

    for(int i=0;i<addressbook->contact_count;i++) // search all contacts
    {
        if(strcmp(email,addressbook->contact_details[i].email)==0) // match found
        {
            printf(YELLOW"Details:\n"RESET);
            printf("Name : %s\nNumber : %s\nEmai : %s\n\n",
                addressbook->contact_details[i].name,
                addressbook->contact_details[i].number,
                addressbook->contact_details[i].email);

            *index=i;                // store index
            return Success;          // success
        }
    }
   
    printf(RED"Contact not found !!!\n"RESET); // no match
    return Failure;
}

void edit_contact(AddressBook *addressbook)
{
    int index=-1;                     // store selected contact index
    int option;                       // menu choice
    Status result=Failure;            // search result status
    char ch;
do
{
    do{
        printf(BLUE "+----------------------------------+\n" RESET); // menu border
        printf(BLUE "|" RESET "        "YELLOW "Edit Contact" RESET"             "BLUE  " |\n" RESET); // title
        printf(BLUE "+----------------------------------+\n" RESET);
        printf(BLUE "| 1. Search by Name                |\n" RESET);
        printf(BLUE "| 2. Search by Contact             |\n" RESET);
        printf(BLUE "| 3. Search by Mail                |\n" RESET);
        printf(BLUE "| 4. Return to Main Menu           |\n" RESET);
        printf(BLUE "+----------------------------------+\n\n" RESET);

        printf("Enter the option : ");     // take input

        if(scanf(" %d",&option)!=1){       // validate input
            printf(RED"\nInvalid option !!!\n"RESET);
            while(getchar()!='\n');        // clear buffer
            continue;
        }

        while(getchar()!='\n');            // clear extra input
        printf("\n");
        
        switch(option)
        {
            case 1:
            result=search_name(addressbook,&index);   // function call for search by name
            break;

            case 2:
            result=search_number(addressbook,&index); // function call for search by number
            break;

            case 3:
            result=search_email(addressbook,&index);  // function call for search by email
            break;

            case 4:
            printf("Return to main menu\n");          // exit
            return;

            default:
            printf(RED"Invalid option\n"RESET);       // invalid choice
            break;
        }

    }while(option<4 && result!=Success);   // repeat until found or exit

    if(result==Failure)                    // if not found
    {
        printf(RED"Contact not found!!!\n"RESET);
        return ;
    }
    
    int mode;                              // edit option

    printf(BLUE "+----------------------------------+\n" RESET);
    printf(BLUE "|" RESET "        "YELLOW "Edit Contact" RESET"             "BLUE " |\n" RESET);
    printf(BLUE "+----------------------------------+\n" RESET);
    printf(BLUE "| 1. Edit Name                     |\n" RESET);
    printf(BLUE "| 2. Edit Number                   |\n" RESET);
    printf(BLUE "| 3. Edit Email                    |\n" RESET);
    printf(BLUE "| 4. All                           |\n" RESET);
    printf(BLUE "+----------------------------------+\n\n" RESET);

    printf("Enter option:");
    scanf(" %d",&mode);                  // read edit choice
    printf("\n");

    if(mode==1 || mode==4)               // edit name
    {
        do {
            printf("Enter new name:");
            scanf(" %[^\n]", addressbook->contact_details[index].name); // read name
        } while(validate_name(addressbook->contact_details[index].name)==Failure);  //validate
    }

    if(mode==2 || mode==4)               // edit number
    {
        do {
            printf("Enter new number:");
            scanf(" %[^\n]", addressbook->contact_details[index].number); // read number
        } while(validate_number(addressbook->contact_details[index].number)==Failure ||
                existing_number(addressbook,addressbook->contact_details[index].number,index)==Failure);  //validate+existing
    }

    if(mode==3 || mode==4)               // edit email
    {
        do {
            printf("Enter new email:");
            scanf(" %[^\n]", addressbook->contact_details[index].email); // read email
        } while(validate_email(addressbook->contact_details[index].email)==Failure ||
                existing_email(addressbook,addressbook->contact_details[index].email,index)==Failure); //validate+existing
    }

    printf(GREEN"\nContact edited Successfully :)\n\n"RESET); // success message
    printf(MAGENTA"Do you want to edit another contact: Enter (y/n) :"RESET);
    scanf(" %c", &ch);                    // repeat choice
    printf("\n");

    }while(ch=='Y' || ch=='y'); 

}
 
void delete_contact(AddressBook *addressbook)
{
    char ch;                              // choice to continue deleting

    do
    {
        int option, index = -1;            // menu choice & contact index
        Status result = Failure;           // search result

        do{
            printf(BLUE "+----------------------------------+\n" RESET); 
            printf(BLUE "|" RESET "       "YELLOW "Delete Contact" RESET"            "BLUE " |\n" RESET); // title
            printf(BLUE "+----------------------------------+\n" RESET);
            printf(BLUE "| 1. Search by Name                |\n" RESET);
            printf(BLUE "| 2. Search by Contact             |\n" RESET);
            printf(BLUE "| 3. Search by Mail                |\n" RESET);
            printf(BLUE "| 4. Return to Main Menu           |\n" RESET);
            printf(BLUE "+----------------------------------+\n\n" RESET);

            printf("Enter the option : ");     // take input

            if(scanf(" %d",&option)!=1){       // validate input
                printf(RED"\nInvalid option !!!\n"RESET);
                while(getchar()!='\n');        // clear buffer
                continue;
            }

            while(getchar()!='\n');            // clear extra input
            printf("\n");
            
            switch(option)
            {
                case 1:
                    result = search_name(addressbook,&index);   // function call for search by name
                    break;

                case 2:
                    result = search_number(addressbook,&index); // function call for search by number
                    break;

                case 3:
                    result = search_email(addressbook,&index);  // function call for search by email
                    break;

                case 4:
                    return;                  // exit to main menu

                default:
                    printf(RED"Invalid option !!!\n"RESET);
            }

        }while(option < 4 && result != Success); // repeat until found

        if(result == Failure)                   // if not found
        {
            printf(RED"Contact not found!!!\n"RESET);
        }
        else
        {
            printf(MAGENTA"Are you sure want to delete tHis contact : (Y/N) :"RESET);
            scanf(" %c",&ch);                  // confirmation

            if(ch=='Y' || ch=='y')             // delete if confirmed
            {
                for(int i = index; i < addressbook->contact_count - 1; i++) // shift contacts
                {
                    addressbook->contact_details[i] =
                        addressbook->contact_details[i + 1];
                }

                addressbook->contact_count--;  // reduce count
                printf(GREEN"Contact deleted Successfully :)\n\n"RESET);
            }
            else
            {
                printf(GREEN"Contact not deleted\n"RESET); // cancelled
            } 
        }
    
        printf(MAGENTA"Do you want to delete another contact: Enter (y/n) :"RESET);
        scanf(" %c", &ch);                    // repeat choice
        printf("\n");

    }while(ch=='Y' || ch=='y');              // loop if yes
}

Status load_detail(AddressBook *addressbook)
{
    FILE *fp=fopen("contacts.txt","r");      // open file in read mode

    if(fp==NULL)                             // check if file exists
    {
        printf(RED"No contact found !!! Add first !!!\n"RESET);
        return Failure;
    }

    addressbook->contact_count=0;            // reset count

    while(addressbook->contact_count<100 &&  // limit max contacts
          fscanf(fp," %[^,],%[^,],%[^\n]",   // read name, number, email
                addressbook->contact_details[addressbook->contact_count].name,
                addressbook->contact_details[addressbook->contact_count].number,
                addressbook->contact_details[addressbook->contact_count].email)!=EOF)
    {
        addressbook->contact_count++;        // increment count
    }

    fclose(fp);                              // close file

    printf(GREEN"\nContact Loaded Successfully :)\n"RESET);
    return Success;
}


Status save_contacts(AddressBook*addressbook)
{
    FILE *fp = fopen("contacts.txt", "w");   // open file in write mode

    for (int i = 0; i < addressbook->contact_count; i++) // loop through contacts
    {
        fprintf(fp, "%s,%s,%s\n",            // write contact to file
            addressbook->contact_details[i].name,
            addressbook->contact_details[i].number,
            addressbook->contact_details[i].email);
    }

    fclose(fp);                              // close file

    printf(GREEN"Contacts saved successfully :)\n\n"RESET);
    return Success;
}