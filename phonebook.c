#include <stdio.h>
#include <string.h>

// Structure for contact
struct Contact {
    char name[50];
    char phone[20];
};

// Function ff
void addContact();
void searchContact();
void updateContact();
void deleteContact();
void displayContacts();

int main() {
    int choice;

    while(1) {
        printf("\n===== PHONEBOOK DIRECTORY =====\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact\n");
        printf("3. Update Contact\n");
        printf("4. Delete Contact\n");
        printf("5. Display All Contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addContact(); break;
            case 2: searchContact(); break;
            case 3: updateContact(); break;
            case 4: deleteContact(); break;
            case 5: displayContacts(); break;
            case 6: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}

// Add Contact
void addContact() {
    FILE *fp;
    struct Contact c;

    fp = fopen("phonebook.txt", "a");

    printf("Enter Name: ");
    fflush(stdin);
    gets(c.name);

    printf("Enter Phone: ");
    gets(c.phone);

    fwrite(&c, sizeof(c), 1, fp);

    fclose(fp);
    printf("\nContact Added Successfully!\n");
}

// Search Contact
void searchContact() {
    FILE *fp;
    struct Contact c;
    char name[50];
    int found = 0;

    fp = fopen("phonebook.txt", "r");

    printf("Enter Name to Search: ");
    fflush(stdin);
    gets(name);

    while(fread(&c, sizeof(c), 1, fp)) {
        if(strcmp(c.name, name) == 0) {
            printf("\nRecord Found:\n");
            printf("Name: %s\n", c.name);
            printf("Phone: %s\n", c.phone);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if(!found)
        printf("\nContact Not Found!\n");
}

// Update Contact
void updateContact() {
    FILE *fp, *ft;
    struct Contact c;
    char name[50];
    int found = 0;

    fp = fopen("phonebook.txt", "r");
    ft = fopen("temp.txt", "w");

    printf("Enter Name to Update: ");
    fflush(stdin);
    gets(name);

    while(fread(&c, sizeof(c), 1, fp)) {
        if(strcmp(c.name, name) == 0) {
            printf("\nExisting Record Found! Enter New Details\n");
            printf("Enter New Name: ");
            fflush(stdin);
            gets(c.name);
            printf("Enter New Phone: ");
            gets(c.phone);
            found = 1;
        }
        fwrite(&c, sizeof(c), 1, ft);
    }

    fclose(fp);
    fclose(ft);

    remove("phonebook.txt");
    rename("temp.txt", "phonebook.txt");

    if(found)
        printf("\nContact Updated Successfully!\n");
    else
        printf("\nContact Not Found!\n");
}

// Delete Contact
void deleteContact() {
    FILE *fp, *ft;
    struct Contact c;
    char name[50];
    int found = 0;

    fp = fopen("phonebook.txt", "r");
    ft = fopen("temp.txt", "w");

    printf("Enter Name to Delete: ");
    fflush(stdin);
    gets(name);

    while(fread(&c, sizeof(c), 1, fp)) {
        if(strcmp(c.name, name) != 0) {
            fwrite(&c, sizeof(c), 1, ft);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(ft);

    remove("phonebook.txt");
    rename("temp.txt", "phonebook.txt");

    if(found)
        printf("\nContact Deleted Successfully!\n");
    else
        printf("\nContact Not Found!\n");
}

// Extra Feature: Display all contacts
void displayContacts() {
    FILE *fp;
    struct Contact c;

    fp = fopen("phonebook.txt", "r");

    printf("\n==== Contact List ====\n");

    while(fread(&c, sizeof(c), 1, fp)) {
        printf("\nName: %s", c.name);
        printf("\nPhone: %s\n", c.phone);
    }

    fclose(fp);
}

