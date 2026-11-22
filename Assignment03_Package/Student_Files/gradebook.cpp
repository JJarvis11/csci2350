// CSCI 2350 - Assignment 3 - Task C
// Name: Joseph Jarvis
// Alex missed the Lab 3 deadline. Is it still worth submitting Lab 3 late?
// Write main so it prints the three reports in expected/gradebook.txt.
#include <iostream>
#include <string>
#include "grade_item.h"

void printReport(const std::string& title, const GradeItem* items[], int count);

int main()
{
    // Write the Task C program here. The handout lists Alex's grade items
    // and the three reports. Create every object in main. Do not use new.
    GradeItem hw1 = GradeItem("Homework 1", 9, 10);
    Lab l1 = Lab("Lab 1", 20, 20, 0);
    Lab l2 = Lab("Lab 2", 18, 20, 2);
    Quiz q1 = Quiz("Quiz 1", 6, 8, 10);
    Exam mid = Exam("Midterm", 78, 100, 5);
    GradeItem l3s = GradeItem("Lab 3", 0, 20);
    Lab l3l = Lab("Lab 3", 19, 20, 4);
    const GradeItem* currentGrades[] = {&hw1, &l1, &l2, &q1, &mid};
    const GradeItem* plan1[] = {&hw1, &l1, &l2, &q1, &mid, &l3s};
    const GradeItem* plan2[] = {&hw1, &l1, &l2, &q1, &mid, &l3l};
    printReport("Current grades", currentGrades, 5);
    std::cout << "\n";
    printReport("Plan 1: skip Lab 3", plan1, 6);
    std::cout << "\n";
    printReport("Plan 2: submit Lab 3 four days late", plan2, 6);
    return 0;
}
