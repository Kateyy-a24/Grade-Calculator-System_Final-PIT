 #include <stdio.h>

float computeAverage(float q1, float q2, float q3, float q4);
void saveRecord(char name[], float q1, float q2, float q3, float q4, float average);
void viewRecords();

int main() {
    char name[50];
    float q1, q2, q3, q4, average;
    char choice;
    int menu;

    do {
        printf("\n=====================================\n");
        printf("        GRADE CALCULATOR SYSTEM      \n");
        printf("=====================================\n");
        printf("[1] Add Student Grade\n");
        printf("[2] View Saved Records\n");
        printf("[3] Exit\n");
        printf("Enter choice: ");
        scanf("%d", &menu);
        getchar(); 

        if (menu == 1) {
            printf("\nEnter Complete Name: ");
            scanf(" %49[^\n]", name);
             
            printf("Enter first quarter grade: ");
            scanf("%f", &q1);

            printf("Enter second quarter grade: ");
            scanf("%f", &q2);

            printf("Enter third quarter grade: ");
            scanf("%f", &q3);

            printf("Enter fourth quarter grade: ");
            scanf("%f", &q4);

            average = computeAverage(q1, q2, q3, q4);

            printf("\nAverage = %.2f\n", average);

            if (average >= 75) {
                printf("Result: PASSED \n");
                printf("CONGRATULATIONS!, %s YOU'VE PASSED THE SUBJECT!\n", name);
            } else {
                printf("Result: FAILED \n");
                printf("SORRY, %s YOU'VE FAILED THE SUBJECT. BETTER LUCK NEXT TIME!\n", name);
            }

            saveRecord(name, q1, q2, q3, q4, average);
            printf("\nRecord saved successfully!\n");
        }
        else if (menu == 2) {
            viewRecords();
        }
        else if (menu == 3) {
            printf("\nThank you for using the Grade Calculator!\n");
            break;
        }
        else {
            printf("Invalid option! Try again.\n");
        }

        printf("\nDo you want to return to menu? (Y/N): ");
        scanf(" %c", &choice);

    } while (choice == 'Y' || choice == 'y');

    return 0;
}

float computeAverage(float q1, float q2, float q3, float q4) {
    return (q1 + q2 + q3 + q4) / 4;
}

void saveRecord(char name[],float q1, float q2, float q3, float q4, float average) {

    FILE *fp = fopen("grades.txt", "a");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    fprintf(fp, "Name: %s\n", name);
    fprintf(fp, "Q1: %.2f\nQ2: %.2f\nQ3: %.2f\nQ4: %.2f\n", q1, q2, q3, q4);
    fprintf(fp, "Average: %.2f\n", average);
    fprintf(fp, "Result: %s\n", (average >= 75) ? "PASSED" : "FAILED");
    fprintf(fp, " %s\n", (average >= 75) ? "CONGRATULATIONS!, YOU'VE PASSED THE SUBJECT!" : "SORRY, YOU'VE FAILED THE SUBJECT. BETTER LUCK NEXT TIME!");
    fprintf(fp, "========================================\n");

    fclose(fp);
}

void viewRecords() {
    FILE *fp = fopen("grades.txt", "r+");
    char line[200];

    if (fp == NULL) {
        printf("\nNo records found! File does not exist yet.\n");
        return;
    }

    printf("\n===== SAVED RECORDS =====\n");

    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line); 
    }

    fclose(fp);
}