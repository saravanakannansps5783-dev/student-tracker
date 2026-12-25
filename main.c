
#include <stdio.h>
#include "attendence.h"

int main()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("       STUDENT ATTENDANCE TRACKER\n");
        printf("====================================\n");

        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Mark Attendance\n");
        printf("4. View Attendance Records\n");
        printf("5. Calculate Attendance Percentage\n");
        printf("6. Search Student\n");
        printf("7. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                markAttendance();
                break;

            case 4:
                viewAttendance();
                break;

            case 5:
                calculatePercentage();
                break;

            case 6:
                searchStudent();
                break;

            case 7:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 7);

    return 0;
}
