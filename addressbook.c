#include "addressbook.h"
int validate_phn(char *str)
{
    int i,flag=0;
    if(strlen(str)!=10)
    {
        return 0;
    }
    if(!(str[0]>=54 && str[0]<=57))
    {
        return 0;
    }
    for(i=0;str[i]!='\0';i++)
    {
        if(str[i]>=48 && str[i]<=57)
        {
            flag=1;
        }
    }
    for(i=0;str[i]!='\0';i++)
    {
        if(str[i]!=' ')
        {
            flag=1;
        }
    }
    for(i=0;str[i]!='\0';i++)
    {
        if(str[i]=='@')
        {
            flag=1;
        }
    }
    if(flag==0)
    {
        return 0;
    }
    return 1;
}

int validate_email(char *str)
{
    int len,i;
    len=strlen(str);
    char str1[]=".com";
    if(strcmp(str+len-4,str1)!=0)
    {
        return 0;
    }
    if(str[0]=='@')
    {
        return 0;
    }
    if(str[len-5]=='@')
    {
        return 0;
    }
    for(i=0;str[i]!='\0';i++)
    {
        if(str[i]>=65 && str[i]<=90)
        {
            str[i]=tolower(str[i]);
        }
    }
    return 1;
}
void search_name(struct AddressBook *addressBook)
{
    addressBook->ir_size=0;
    int x=0,i;
    char str[20];
    do
    {
        addressBook->ir_size=0;
        x=0;
    printf("\nEnter the Name:");
    scanf("%s",str);
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcasestr(addressBook->contacts[i].name,str))
        {
            addressBook->index_record[addressBook->ir_size]=i;
            addressBook->ir_size++;
            printf("%d: Name:%s\nPhn:%s\nemail:%s\n",addressBook->ir_size,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            x=2;
        }
    }
    if(x==2)
    {
        printf("\nTo search again another press 1 else press 2 :");
        scanf("%d",&x);
    }
    if(x==0)
    {
    printf("\nContact not found");
    printf("\nfor searching again press 1 for exit press 2 :");
    scanf("%d",&x);
    }
    }
    while(x==1);

}
void search_num(struct AddressBook *addressBook)
{
    int x=0,i;
    char str[20];
    do
    {
        x=0;
    printf("\nEnter the Number:");
    scanf("%s",str);
    x=0;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcasestr(addressBook->contacts[i].phone,str))
        {
            addressBook->index_record[addressBook->ir_size]=i;
            addressBook->ir_size++;
            printf("%d: Name:%s\nPhn:%s\nemail:%s\n",addressBook->ir_size,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            //break;
            x=2;
        }
    }
    if(x==2)
    {
    printf("\nTo search again another press 1 :");
    scanf("%d",&x);
    }
    if(x==0)
    {
    printf("\nContact not found");
    printf("\nfor searching again press 1 for exit press 2 :");
    scanf("%d",&x);
    }
    }
    while(x==1);

}
void search_email(struct AddressBook *addressBook)
{
    int x=0,i;
    char str[20];
    do
    {
    printf("\nEnter the email:");
    scanf("%s",str);
    x=0;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(strcasestr(addressBook->contacts[i].email,str))
        {
            addressBook->index_record[addressBook->ir_size]=i;
            addressBook->ir_size++;
            printf("%d: Name:%s\nPhn:%s\nemail:%s\n",addressBook->ir_size,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            x=2;
            //break;
        }
    }
    if(x==2)
    {
        printf("\nTo search again another press 1 else press 2 :");
        scanf("%d",&x);
    }
    if(x==0)
    {
    printf("\nContact not found");
    printf("\nfor searching again press 1 for exit press 2 :");
    scanf("%d",&x);
    }
    }
    while(x==1);

}
void add_contact(struct AddressBook *addressBook)
{
    int i;
    int x,j,executed;
    i=addressBook->contactCount;
    executed=0;
    do
    {
        if(executed==1)
        {
            printf("The Entered name is not Acceptable\n ");
        }
    x=0;
    printf("Enter the Name:");
    scanf("%s",addressBook->contacts[i].name);
    for(j=0;j<addressBook->contactCount;j++)
    {
        if(strcmp(addressBook->contacts[i].name,addressBook->contacts[j].name)==0)
        {
            x=1;
            printf("Already used name\n");
        }
    }
    executed=1;
    }
    while(x==1);
    executed=0;
    do
    {
        if(executed==1)
        {
            printf("The Entered number is not Acceptable\n ");
        }
        x=0;
    printf("Enter the Phone number:");
    scanf("%s",addressBook->contacts[i].phone);
    for(j=0;j<addressBook->contactCount;j++)
    {
        if(strcmp(addressBook->contacts[i].phone,addressBook->contacts[j].phone)==0)
        {
            x=1;
            printf("already saved number\n");
        }
        executed=1;
    }
    } while (validate_phn(addressBook->contacts[i].phone)==0 || x==1);
    executed=0;
    do
    {
        if(executed==1)
        {
            printf("The Entered email is not Acceptable\n");
        }
        x=0;
        printf("Enter the email:");
        scanf("%s",addressBook->contacts[i].email);
        for(j=0;j<addressBook->contactCount;j++)
    {
        if(strcmp(addressBook->contacts[i].email,addressBook->contacts[j].email)==0)
        {
            x=1;
            printf("Already saved email\n");
        }
    }
    executed=1;
    } while (validate_email(addressBook->contacts[i].email)==0 || x==1);
    addressBook->contactCount++;
    printf("Contact saved..");
    
}
void search_contact(struct AddressBook *addressBook)
{
    int option;
    if( addressBook->contactCount== 0 )
	printf("Contact not found\n");
    else
    {
        printf("Select the Option:\n");
        printf("1.Search by name\n2.Search by number\n3.Search by email\n");
        do
        {
        printf("Enter the option number:");
        scanf("%d",&option);
        switch(option)
        {
            case 1:search_name(addressBook);
            break;
            case 2:search_num(addressBook);
            break;
            case 3:search_email(addressBook);
            break;
            default:printf("Enter a valid option");
        };
        }
        while(option>3 || option<=0);
    }
}
void edit_contact(struct AddressBook *addressBook)
{
    int x,option,k,y; 
    k=0;   
    search_contact(addressBook);
    printf("Enter the number of the contact:");
    scanf("%d",&y);
    x=addressBook->index_record[y-1];
    do
    {
    k=0;
    printf("1.Edit the Name\n2.Edit the number\n3.Edit the email\n4.Exit\n");
    printf("Enter the option number:");
    scanf("%d",&option);
    switch(option)
    {
        case 1:printf("Enter the name:");
        scanf("%s",addressBook->contacts[x].name);
        printf("\nto edit again press 1 else press 0:");
        scanf("%d",&k); 
        break;
        case 2:printf("Enter the number:");
        scanf("%s",addressBook->contacts[x].phone);
        printf("\nto edit again press 1 else press 0:");
        scanf("%d",&k);
        break;
        case 3:printf("Enter the email:");
        scanf("%s",addressBook->contacts[x].email);
        printf("\nto edit again press 1 else press 0:");
        scanf("%d",&k);
        break;
        case 4:printf("going back to menu");
        break;
        default:printf("enter a valid option");
        k=1;
    }
    }
    while(k==1);

}
void delete_contact(struct AddressBook *addressBook)
{
    char ch;
    int x=0,y,i,option;
    search_contact(addressBook);
    printf("\nEnter the number of contact to be deleted:");
    scanf("%d",&y);
        x=addressBook->index_record[y-1];
        for(i=x;i<(addressBook->contactCount)-1;i++)
        {
            addressBook->contacts[i]=addressBook->contacts[i+1];
        }
        addressBook->contactCount=addressBook->contactCount-1;
    return;
}
void list_contacts(struct AddressBook *addressBook)
{
    int i;
    for(i=0;i<addressBook->contactCount;i++)
    {
        printf("%d.%s\n %s\n %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    printf("Going back to main menu");
}
void save_contacts_to_file(struct AddressBook *addressBook)
{
    int i;
    FILE *fp;
    fp=fopen("database.csv","w");
    for(i=0;i<addressBook->contactCount;i++)
    {
    fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fp);
}
void load_contacts_from_file(struct AddressBook *addressBook)
{
    FILE *fp;
    fp=fopen("database.csv","r");
    while(fscanf(fp,"%[^,],%[^,],%[^,]",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email)!=EOF)
    {
        addressBook->contactCount++;
    }
    fclose(fp);
}
