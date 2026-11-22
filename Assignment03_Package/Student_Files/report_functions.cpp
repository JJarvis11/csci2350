// CSCI 2350 - Assignment 3 - Task C
// Name: Joseph Jarvis
// Report functions. Keep these function headers. Do not add main to this file.
#include <iomanip>
#include <iostream>
#include <string>
#include "grade_item.h"

double totalPoints(const GradeItem* items[], int count)
{
    double sum = 0;
    if(items == nullptr || count <= 0) return 0;
    for(int i = 0; i < count; i++){
        sum += items[i]->finalPoints();
    }
    return sum;
}

int totalPossible(const GradeItem* items[], int count)
{
    double sum = 0;
    if(items == nullptr || count <= 0) return 0;
    for(int i = 0; i < count; i++){
        sum += items[i]->getPossible();
    }
    return sum;
}

char letterGrade(double percent)
{
    if(percent < 0) return '?';
    if(percent >= 90) return 'A';
    if(percent >= 80) return 'B';
    if(percent >= 70) return 'C';
    if(percent >= 60) return 'D';
    return 'F';
}

void printReport(const std::string& title, const GradeItem* items[], int count)
{
    std::cout << title << "\n";
    if(items == nullptr || count <= 0){
        std::cout << "No grade items\n";
        return;
    }
    for(int i = 0; i < count; i++){
        items[i]->print();
    }
    std::cout << std::fixed << std::setprecision(1);
    double points = totalPoints(items, count);
    double possible = totalPossible(items, count);
    std::cout << "Total: " << points << " / "
        << totalPossible(items, count) << "\n";
    std::cout << "Percent: " << 100 * points / possible << "\n";
    std::cout << "Letter: " << letterGrade(100 * points / possible) << "\n";
}
