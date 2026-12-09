#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

void clear_buffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

typedef struct Expense {
    int id;
    char category[50];
    float amount;
    char date[15];
} ex;

int main() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    int ch;

    while (true) {
        printf("\n===== PERSONAL EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n2. View All Expenses\n3. Filter by Category\n4. Delete Expense\n5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &ch) != 1) {
            clear_buffer();
            printf("Invalid input! Please enter a number.\n");
            continue;
        }

        switch (ch) {
            case 1: {
                ex ptr;

                printf("Enter Expense ID: ");
                scanf("%d", &ptr.id);

                bool exists = false;
                FILE *check = fopen("Expenses.csv", "r");
                if (check != NULL) {
                    char line[150];
                    while (fgets(line, sizeof(line), check) != NULL) {
                        char *t = strtok(line, ",");
                        if (t != NULL && atoi(t) == ptr.id) {
                            exists = true;
                            break;
                        }
                    }
                    fclose(check);
                }

                if (exists) {
                    printf("Error! Expense ID %d already exists.\n", ptr.id);
                    break;
                }

                clear_buffer();
                printf("Enter Category: ");
                fgets(ptr.category, sizeof(ptr.category), stdin);
                ptr.category[strcspn(ptr.category, "\n")] = '\0';

                printf("Enter total amount: Rs.");
                scanf("%f", &ptr.amount);

                printf("Enter date (DD/MM/YYYY): ");
                scanf("%14s", ptr.date);

                for (int j = 0; ptr.category[j] != '\0'; j++) {
                    if (ptr.category[j] == ',') {
                        ptr.category[j] = ' ';
                    }
                }

                FILE *fptr = fopen("Expenses.csv", "a");
                if (fptr == NULL) {
                    perror("Error opening file");
                    break;
                }

                fprintf(fptr, "%d,%s,%.2f,%s\n", ptr.id, ptr.category, ptr.amount, ptr.date);
                fclose(fptr);

                printf("Data successfully entered and saved.\n");
                break;
            }

            case 2: {
                FILE *fptr = fopen("Expenses.csv", "r");
                if (fptr == NULL) {
                    printf("No records found.\n");
                    break;
                }

                char line[150];
                ex ptr;
                float s = 0;

                printf("----------------------------------------------------\n");
                printf("ID     | Category        | Amount       | Date\n");
                printf("----------------------------------------------------\n");

                while (fgets(line, sizeof(line), fptr) != NULL) {
                    line[strcspn(line, "\n")] = '\0';

                    char *t = strtok(line, ",");
                    if (t != NULL) ptr.id = atoi(t);

                    t = strtok(NULL, ",");
                    if (t != NULL) strcpy(ptr.category, t);

                    t = strtok(NULL, ",");
                    if (t != NULL) {
                        ptr.amount = atof(t);
                        s += ptr.amount;
                    }

                    t = strtok(NULL, ",");
                    if (t != NULL) strcpy(ptr.date, t);

                    printf("%-6d | %-15s | Rs.%-9.2f | %s\n", ptr.id, ptr.category, ptr.amount, ptr.date);
                }

                printf("----------------------------------------------------\n");
                printf("Total amount: Rs.%.2f\n", s);
                fclose(fptr);
                break;
            }

            case 3: {
                FILE *fptr = fopen("Expenses.csv", "r");
                if (fptr == NULL) {
                    printf("No records found.\n");
                    break;
                }

                char line[150], target[50];
                ex ptr;
                float s = 0;
                bool found = false;

                clear_buffer();
                printf("Enter category to be filtered by: ");
                fgets(target, sizeof(target), stdin);
                target[strcspn(target, "\n")] = '\0';

                printf("----------------------------------------------------\n");
                printf("ID     | Category        | Amount       | Date\n");
                printf("----------------------------------------------------\n");

                while (fgets(line, sizeof(line), fptr) != NULL) {
                    line[strcspn(line, "\n")] = '\0';

                    char *t = strtok(line, ",");
                    if (t != NULL) ptr.id = atoi(t);

                    t = strtok(NULL, ",");
                    if (t != NULL) strcpy(ptr.category, t);

                    t = strtok(NULL, ",");
                    if (t != NULL) ptr.amount = atof(t);

                    t = strtok(NULL, ",");
                    if (t != NULL) strcpy(ptr.date, t);

                    if (strcmp(ptr.category, target) == 0) {
                        printf("%-6d | %-15s | Rs.%-9.2f | %s\n", ptr.id, ptr.category, ptr.amount, ptr.date);
                        s += ptr.amount;
                        found = true;
                    }
                }

                printf("----------------------------------------------------\n");
                if (!found) printf("No records found.\n");
                else printf("Total amount: Rs.%.2f\n", s);
                fclose(fptr);
                break;
            }

            case 4: {
                FILE *fptr = fopen("Expenses.csv", "r");
                if (fptr == NULL) {
                    printf("No records found.\n");
                    break;
                }

                FILE *ftemp = fopen("Temp.csv", "w");
                if (ftemp == NULL) {
                    perror("Error creating temporary file");
                    fclose(fptr);
                    break;
                }

                char line[150], copy[150];
                int del_id;
                bool found = false;

                printf("Enter the record ID to be deleted: ");
                scanf("%d", &del_id);

                while (fgets(line, sizeof(line), fptr) != NULL) {
                    strcpy(copy, line);

                    char *t = strtok(line, ",");
                    if (t != NULL && atoi(t) == del_id) {
                        found = true;
                        continue;
                    }

                    fputs(copy, ftemp);
                }

                fclose(fptr);
                fclose(ftemp);

                if (found) {
                    remove("Expenses.csv");
                    rename("Temp.csv", "Expenses.csv");
                    printf("Record removed.\n");
                } else {
                    remove("Temp.csv");
                    printf("Record ID %d not found.\n", del_id);
                }
                break;
            }

            case 5:
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}
