
#include <stdio.h>
#include <string.h>
#include "attendence.h"

void addStudent()
{
    struct Student s, temp;
    FILE *fp;
    int count = 0;

    fp = fopen("students.txt", "a+");

    if (fp == NULL)
    {
        printf("File opening error!\n");
        return;
    }

    rewind(fp);

    while (fscanf(fp, "%d %49s %d %d",
                  &temp.rollNo, temp.name,
                  &temp.present, &temp.absent) == 4)
    {
        count++;
    }

    if (count >= MAX_STUDENTS)
    {
        printf("Maximum 20 students allowed!\n");
        fclose(fp);
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNo);

    if (s.rollNo <= 0)
    {
        printf("Invalid roll number!\n");
        fclose(fp);
        return;
    }

    rewind(fp);

    while (fscanf(fp, "%d %49s %d %d",
                  &temp.rollNo, temp.name,
                  &temp.present, &temp.absent) == 4)
    {
        if (temp.rollNo == s.rollNo)
        {
            printf("Roll number already exists!\n");
            fclose(fp);
            return;
        }
    }

    printf("Enter Student Name (one word): ");
    scanf("%49s", s.name);

    s.present = 0;
    s.absent = 0;

    fprintf(fp, "%d %s %d %d\n",
            s.rollNo, s.name,
            s.present, s.absent);

    printf("Student added successfully!\n");

    fclose(fp);
}

void viewStudents()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("\n----- STUDENT DETAILS -----\n");
    printf("Roll No\tName\tPresent\tAbsent\n");

    while (fscanf(fp, "%d %49s %d %d",
                  &s.rollNo, s.name,
                  &s.present, &s.absent) == 4)
    {
        printf("%d\t%s\t%d\t%d\n",
               s.rollNo, s.name,
               s.present, s.absent);
    }

    fclose(fp);
}

void markAttendance()
{
    struct Student s;
    FILE *fp, *temp;
    int roll, status, found = 0;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("Temporary file error!\n");
        fclose(fp);
        return;
    }

    while (fscanf(fp, "%d %49s %d %d",
                  &s.rollNo, s.name,
                  &s.present, &s.absent) == 4)
    {
        if (s.rollNo == roll)
        {
            found = 1;

            printf("Enter 1 for Present or 0 for Absent: ");
            scanf("%d", &status);

            if (status == 1)
                s.present++;
            else if (status == 0)
                s.absent++;
            else
                printf("Invalid attendance status!\n");
        }

        fprintf(temp, "%d %s %d %d\n",
                s.rollNo, s.name,
                s.present, s.absent);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (rename("temp.txt", "students_new.txt") == 0)
        {
            if (remove("students.txt") == 0 &&
                rename("students_new.txt", "students.txt") == 0)
            {
                printf("Attendance updated successfully!\n");
            }
            else
            {
                printf("File replacement error!\n");
            }
        }
        else
        {
            printf("File rename error!\n");
        }
    }
    else
    {
        remove("temp.txt");
        printf("Student not found!\n");
    }
}

void viewAttendance()
{
    struct Student s;
    FILE *fp;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("No attendance records found!\n");
        return;
    }

    printf("\n----- ATTENDANCE RECORDS -----\n");
    printf("Roll No\tName\tPresent\tAbsent\n");

    while (fscanf(fp, "%d %49s %d %d",
                  &s.rollNo, s.name,
                  &s.present, &s.absent) == 4)
    {
        printf("%d\t%s\t%d\t%d\n",
               s.rollNo, s.name,
               s.present, s.absent);
    }

    fclose(fp);
}

void calculatePercentage()
{
    struct Student s;
    FILE *fp;
    int roll, found = 0, total;
    float percentage;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %49s %d %d",
                  &s.rollNo, s.name,
                  &s.present, &s.absent) == 4)
    {
        if (s.rollNo == roll)
        {
            found = 1;

            total = s.present + s.absent;

            if (total == 0)
                percentage = 0;
            else
                percentage =
                    (float)s.present / total * 100;

            printf("\nStudent Name: %s\n", s.name);
            printf("Total Classes: %d\n", total);
            printf("Present: %d\n", s.present);
            printf("Absent: %d\n", s.absent);
            printf("Attendance Percentage: %.2f%%\n",
                   percentage);

            break;
        }
    }

    if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

void searchStudent()
{
    struct Student s;
    FILE *fp;
    int roll, found = 0;

    fp = fopen("students.txt", "r");

    if (fp == NULL)
    {
        printf("No student records found!\n");
        return;
    }

    printf("Enter Roll Number to Search: ");
    scanf("%d", &roll);

    while (fscanf(fp, "%d %49s %d %d",
                  &s.rollNo, s.name,
                  &s.present, &s.absent) == 4)
    {
        if (s.rollNo == roll)
        {
            found = 1;

            printf("\n----- STUDENT FOUND -----\n");
            printf("Roll Number: %d\n", s.rollNo);
            printf("Name: %s\n", s.name);
            printf("Present: %d\n", s.present);
            printf("Absent: %d\n", s.absent);

            break;
        }
    }

    if (!found)
        printf("Student not found!\n");

    fclose(fp);
}

