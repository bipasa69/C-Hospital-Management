#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for Patient data
struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
    char room[10];
};

// Function Prototypes
void addPatient();
void viewPatients();
void searchPatient();

int main() {
    int choice;

    while(1) {
        printf("\n--- Hospital Management System ---");
        printf("\n1. Add Patient Record");
        printf("\n2. View All Patients");
        printf("\n3. Search Patient by ID");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: searchPatient(); break;
            case 4: exit(0);
            default: printf("\nInvalid Choice! Try again.");
        }
    }
    return 0;
}

void addPatient() {
    FILE *fp = fopen("hospital.txt", "ab"); // Open in append-binary mode
    struct Patient p;

    printf("\nEnter Patient ID: ");
    scanf("%d", &p.id);
    printf("Enter Name: ");
    scanf(" %[^\n]s", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Disease: ");
    scanf(" %[^\n]s", p.disease);
    printf("Enter Room No: ");
    scanf("%s", p.room);

    fwrite(&p, sizeof(struct Patient), 1, fp);
    fclose(fp);
    printf("\nRecord added successfully!");
}

void viewPatients() {
    FILE *fp = fopen("hospital.txt", "rb");
    struct Patient p;

    if (fp == NULL) {
        printf("\nNo records found.");
        return;
    }

    printf("\nID\tName\t\tAge\tDisease\t\tRoom");
    printf("\n---------------------------------------------------------");
    while(fread(&p, sizeof(struct Patient), 1, fp)) {
        printf("\n%d\t%s\t\t%d\t%s\t\t%s", p.id, p.name, p.age, p.disease, p.room);
    }
    fclose(fp);
}

void searchPatient() {
    FILE *fp = fopen("hospital.txt", "rb");
    struct Patient p;
    int id, found = 0;

    printf("\nEnter Patient ID to search: ");
    scanf("%d", &id);

    while(fread(&p, sizeof(struct Patient), 1, fp)) {
        if(p.id == id) {
            printf("\nRecord Found:");
            printf("\nName: %s\nAge: %d\nDisease: %s\nRoom: %s", p.name, p.age, p.disease, p.room);
            found = 1;
            break;
        }
    }
    if(!found) printf("\nPatient not found.");
    fclose(fp);
}