
#ifndef ATTENDANCE_H
#define ATTENDENCE_H

#define MAX_STUDENTS 20

struct Student
{
    int rollNo;
    char name[50];
    int present;
    int absent;
};

// Function declarations
void addStudent();
void viewStudents();
void markAttendance();
void viewAttendance();
void calculatePercentage();
void searchStudent();

#endif

