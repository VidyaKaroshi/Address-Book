#include "addressbook.h"
#include<string.h>

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"

void save_contacts_to_file(struct AddressBook *addressBook);
int num_validation(char *mobile);
void design();
int search_by_name(struct AddressBook *addressBook);


// Mobile number varification
int num_validation(char *mobile)
{
    int len=strlen(mobile);
    if(!(mobile[0] >='6' && mobile[0] <='9'))                    // checking the condition that number should start with 6,or 7 or 8 or 9
    {
        printf("\nNumber should not start with %c",mobile[0]);
        return 0;
    } 
    if(len !=10)                         // the phone number should contain 10  character
    {
        printf("\nNumber should not be %d",len);
        return 0;
    }
    else           
    {
        for (int i = 0; mobile[i] != '\0'; i++)            // checking each numbers are b/w numeric character or not 
        {
        if(mobile[i] < '0' || mobile[i] > '9' )
        {
            printf("\nNumber should not conatains %c\n",mobile[i]);
            return 0;
        }
        }
        return 1;
    }
    
}

// Email id verification
int mail_validation(char *mail)
{
    if(mail[0]=='@')         // at least mail should contains 1 character
    {
        
        return 0;
    }

    int count=0;
    for(int i=0; mail[i] !='\0'; i++)   
    {   
        if(mail[i]=='@')         // in a mail we should have single @ for that we are checking the condition
        {
            count++;
        }
    }
    if(count>1)
    {
        return 0;
    }
    for(int i=0; mail[i] !='@'; i++)
    {   

        if(!((mail[i]>='a' && mail[i] <='z')||(mail[i]>='0' && mail[i] <='9')))   /* before @ all charcter should be lower latter and there should not be any special character */
        {
           return 0;
        }     
    }

    char *sub=strstr(mail,"@gmail.com");    
    
    int len = strlen(mail);   // checkin whole length size of it is less the  10 it means it only have @gmail.com


    if(len < 10)
    return 0;


    /*
    checking substing and string it one string (ex : xxxx@gmail.com it is the main string sub_str=@gmail.com inside main string we should have our sub_str ) 
    if no substring then, it will return the NULL address    if present means it will return the address of substring
    */

    if(sub !=NULL)
    {
      if(strcmp(mail + len - 10, "@gmail.com") == 0)  // @gmail.com after it should not contains NULL
      return 1;
      
    }
    
    return 0;
}

// add contact
int res;
void add_contact(struct AddressBook *addressBook)
{
   
    design();

    // reading the name
    printf("\nEnter the name to Add: ");
    char na[20];
    scanf(" %[^\n]",na);  //  reading name


    // mobile number
    char mobile[15];                                    
    printf("\nEnter the phone number of digit 10: ");
    do
    {
    scanf("%s",mobile);
    res=num_validation(mobile);     // calling number validation function
    if(res==0)                      // if it return 0 means invalid so we are writing whole code into loop it wl run till thecorrect validation
    {
    printf("\nInvalid: Please enter the valid number: ");
    }

    // for duplication
    if((addressBook->contactCount)>0)         // initial contactcount is 0 and phone number should not be repeat so we r using this condition
    {
        for(int i=0; i<addressBook->contactCount; i++)
        {
            if(!(strcmp(addressBook->contacts[i].phone,mobile)))
            {
                printf("\nNumber is already  exists\nPlease Enter different number: ");
                res=0;
                break;     // if it already  existsit terminate the loop 
            }
        }
    }
    }while (res==0);

    // reading Email
    char mail[100];
    printf("\nEnter the mail: ");
    do
    {
        scanf("%s",mail);
        res=mail_validation(mail); 
        if(res==0)
        {
            printf("\nInvalid: Please enter the valid Email : %s \n",mail);
        }

        // checking for duplicate email
        if((addressBook->contactCount)>0)
         {
        for(int i=0; i<addressBook->contactCount; i++)
        {
            if(!(strcmp(addressBook->contacts[i].email,mail)))
            {
                printf("\nNumber is already exist \nPlease Enter different Email: ");
               
                res=0;
                break;
            }
        }
        }
    
    } while (res==0);
    
    // we are compying temparyly defined and verified variable and storing them into their original variable 

    strcpy(addressBook->contacts[addressBook->contactCount].name,na);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,mobile);
    strcpy(addressBook->contacts[addressBook->contactCount].email,mail);
   
    design();
    printf("\nSucessfully saved 🙌\n");

    design();
    (*addressBook).contactCount++;   // every time when we adding conatact then we have increase contactCount 

}


// serach function
void search_contact(struct AddressBook *addressBook)
{
    
    int flag=0;
    printf(CYAN "\n1.search by name\n2.Search by phone number\n3.Search by email id\nSelect one 🤳:" RESET);
    
    int op;
    scanf("%d",&op);     // selecting option

    design();      // for decuration 

    switch (op)
    {
        case 1:
        addressBook->ir_size=0;
        printf("\nEnter the name to Search :");
        char na[20];
        scanf(" %[^\n]s",na);     // a temparary variable
        
        design();

        printf("\n");
        for(int i=0; i<addressBook->contactCount;i++)
        {
           
          if(!(strcmp((addressBook->contacts[i].name),na)))
          { 
            flag=1;
            addressBook->index_record[addressBook->ir_size]=i;       // if name match it will print the index with 1 2 ... insted of their contactcount index
            addressBook->ir_size++;                                  // we are increasing that ir_size
            printf("%4d %20s %30s %39s\n",addressBook->ir_size,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email); // it wl print the new index with name, mail and number
            design();
           }
           
        }
       
        if(flag==0)
        {
            printf(RED "\nContact not found 😒" RESET);
            search_contact(addressBook);        // if user enter invalid inf then it wl again go to search contact
        }
        break;

        case 2:
        addressBook->ir_size=0;
        char mobile[15];                                    
        printf("\nEnter the phone number of digit 10: ");
        do
        {
            scanf("%s",mobile);
            res=num_validation(mobile);
            
            if(res==0)
            {
                printf("\nInvalid: Please enter the valid number: ");
            }

        }while (res==0);

        if(res==1)
        {
            design();
            int flag=0;
            printf("\n");
            for(int i=0; i<addressBook->contactCount; i++)
            {
                if(!(strcmp((addressBook->contacts[i].phone),mobile)))
                { 
                   flag=1;
                   addressBook->index_record[addressBook->ir_size]=i;
                   addressBook->ir_size++;
                   printf("%3d %13s %20s %32s\n",addressBook->ir_size,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                   design();
                }
            }
            if(flag==0)
            {
               printf(RED "\nContact not found" RESET);
               search_contact(addressBook);        // if user enter invalid inf then it wl again go to search contact
            }
        }
        break;

        case 3:
        addressBook->ir_size=0;
        char mail[100];
        printf("\nEnter the mail: ");
        do
        {
        scanf("%s",mail);
        res=mail_validation(mail); 
        if(res==0)
        {
            printf("\nInvalid: Please enter the valid Email 😑");
        }

        } while (res==0);
        if(res==1)
        {
            design();

            int flag=0;
            printf("\n");
            for(int i=0; i<addressBook->contactCount; i++)
            {
                if(!(strcmp((addressBook->contacts[i].email),mail)))
                { 
                  flag=1;
                  addressBook->index_record[addressBook->ir_size]=i;    // if name match it will print the index with 1 2 ... insted of their contactcount index
                  addressBook->ir_size++;                                  // we are increasing that ir_size
                 
                  printf("%3d %13s %20s %32s\n",addressBook->ir_size,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
                  
                }
             }
             design();
            if(flag==0)
            {
            printf(RED "\nContact not found" RESET);
            search_contact(addressBook);        // if user enter invalid inf then it wl again go to search contact
            }
        }
        break;

        default:
        printf("\nEnter valid option:");
        break;
    }
}

void edit_contact(struct AddressBook *addressBook)
{
    search_contact(addressBook);

        int a;
        printf("\nEnter the which index you want to edit: ");
        scanf("%d",&a);                                          // user selecting which index they wants to edit 

        printf(CYAN "Select parameter you want to edit 😎\n1)Name\n2)Mobile\n3)Email" RESET);
        int n;
        
        int i=addressBook->index_record[a-1];
        scanf("%d",&n);                                // which parameter they wants to edit
        if(n==1)
        {
          char na[20];
          printf("\nEnetr new name 😊: ");
          scanf(" %[^\n]s",na);                         // temparary name
          strcpy((addressBook->contacts[i].name),na);           // copying temparary name into main name
        }      
    
        else if(n==2)
        {
           char mobile[20];
           printf("\nEnetr new number🔢 : ");
           scanf("%s",mobile);                      // temparary mobile number
           strcpy((addressBook->contacts[i].phone),mobile);   // copying temparary mobile number into main mobile number
        }

        else if(n==3)
        {
           char mail[20];
           printf("\nEnter new email 📧: ");
           scanf("%s",mail);                           // temparary Email ID
           strcpy((addressBook->contacts[i].email),mail);   // copying temparary Email ID into main Email ID
        }

        else
        {
           printf("\nInvalid:");
        }

}

// deleting the conatact
void delete_contact(struct AddressBook *addressBook)
{
    search_contact(addressBook);
    int a;
    printf("\nEnter the which index you want to delete : ");
    scanf("%d",&a);
        
    printf(YELLOW "\nDo you want to delete(Y/N) ⁉️ :" RESET);
    char ch;
    scanf(" %c",&ch);           
    if(ch=='y' || ch=='Y')                // confirming that user wants to delete the conatct or not
    {
        int  index =addressBook->index_record[a-1];                    // inside the index we are storeing index user wants to delete(user prapered index)
        for (int i = index; i < (addressBook->contactCount)-1; i++)     // this loop should start with the index which user pressed
        {

            // we are left shifting all contact
            strcpy((addressBook->contacts[i].name),(addressBook->contacts[i+1].name));    
            strcpy((addressBook->contacts[i].phone),(addressBook->contacts[i+1].phone));
            strcpy((addressBook->contacts[i].email),(addressBook->contacts[i+1].email));
        
        }
        addressBook->contactCount--;    // after left shiftingit last index wl be empty so we are decreasing that contacatcount 
    }
    else
    {
        printf("\nExisting...");
    }

}

void list_contacts(struct AddressBook *addressBook)
{
   
   printf(GREEN);
   printf("╔══════════════════════════╗\n");
   printf("║ Total Contacts : %-7d ║\n", addressBook->contactCount);
   printf("╚══════════════════════════╝\n");
   printf(RESET);

   printf(CYAN "╔══════╦═══════════════╦═══════════════╦══════════════════════════════╗\n" RESET);
   printf(CYAN "║ SI#  ║ Name          ║ Mobile No.    ║ Mail Id                      ║\n" RESET);
   printf(CYAN "╠══════╬═══════════════╬═══════════════╬══════════════════════════════╣\n" RESET);

for(int i = 0; i < addressBook->contactCount; i++)
{
    printf(GREEN "║ %-4d ║ " RESET YELLOW "%-13s " RESET GREEN "║ %-13s ║ " RESET BLUE "%-28s ║\n" RESET,i,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
}

printf(CYAN "╚══════╩═══════════════╩═══════════════╩══════════════════════════════╝\n" RESET);
   
}

// this function is to load the contact from file to structure
void load_contacts_from_file(struct AddressBook *addressBook)
{
    int i=0;
    addressBook->contactCount=0;
    FILE *rp;
    rp=fopen("database.csv","r"); // we are opening the file in which our data where present
    while((fscanf(rp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email)) != EOF) // we are reading data till end of file
    {
        addressBook->contactCount++;       // to print all contact we are increasing the countactcount
        i++;
    }
    
    fclose(rp);            // closing the file
}


// saving the contacts to file 
void save_contacts_to_file(struct AddressBook *addressBook)
{
    FILE *wp=fopen("database.csv","w");      // taking i/p so file is in write mode it will write all data from the structure to file
    for (int i = 0; i < (addressBook->contactCount); i++)     // saving all the contact from structure to file 
    {
        fprintf(wp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
  
    fclose(wp);
}


void design()
{
    printf("\n");
    int i=0;
    while (i<30)
    {
        printf("===");
        i++;
    }
}
