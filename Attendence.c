#include <stdio.h>
#include <stdlib.h>
#include <string.h>

union Info {
    int attendance;  // 1 = Present, 0 = Absent
};

struct Student {
    int id;
    char name[50];
    union Info info;
};

int main() {
    struct Student s[50];
    int n, i, choice, id, found;
    char ch;
    FILE *fp;

    printf("Enter number of students (max 50): ");
    scanf("%d", &n);

    // Input student details using for loop
    for(i = 0; i < n; i++) {
        printf("\nEnter details of student %d\n", i + 1);
        printf("Enter Student ID: ");
        scanf("%d", &s[i].id);
        printf("Enter Student Name: ");
        scanf(" %[^\n]", s[i].name);
    }

    // Menu using do-while and switch
    do {
        printf("\n===== STUDENT ATTENDANCE MANAGEMENT =====\n");
        printf("1. Mark Attendance\n");
        printf("2. View Attendance\n");
        printf("3. Search Student\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                fp = fopen("attendance.txt", "w");
                if(fp == NULL) {
                    printf("Error opening file!\n");
                    exit(1);
                }

                for(i = 0; i < n; i++) {
                    printf("Mark attendance for %s (P/A): ", s[i].name);
                    scanf(" %c", &ch);
                    if(ch == 'P' || ch == 'p')
                        s[i].info.attendance = 1;
                    else
                        s[i].info.attendance = 0;

                    fprintf(fp, "%d\t%s\t%s\n", s[i].id, s[i].name,
                            (s[i].info.attendance ? "Present" : "Absent"));
                }
                fclose(fp);
                printf("Attendance recorded successfully.\n");
                break;

            case 2:
                fp = fopen("attendance.txt", "r");
                if(fp == NULL) {
                    printf("No attendance record found!\n");
                    break;
                }

                printf("\nID\tName\t\tStatus\n");
                printf("----------------------------------\n");

                char name[50], status[20];
                int sid;
                while(fscanf(fp, "%d %[^\t] %s", &sid, name, status) != EOF) {
                    printf("%d\t%s\t\t%s\n", sid, name, status);
                }
                fclose(fp);
                break;

            case 3:
                printf("Enter Student ID to search: ");
                scanf("%d", &id);
                found = 0;

                fp = fopen("attendance.txt", "r");
                if(fp == NULL) {
                    printf("No attendance record found!\n");
                    break;
                }

                while(fscanf(fp, "%d %[^\t] %s", &sid, name, status) != EOF) {
                    if(sid == id) {
                        printf("Record Found: %d\t%s\t%s\n", sid, name, status);
                        found = 1;
                        break;
                    }
                }
                fclose(fp);

                if(!found)
                    printf("Student with ID %d not found.\n", id);
                break;

            case 4:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while(choice != 4);

    return 0;
}
