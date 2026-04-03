#pragma once
#include <string>

class Student {
public:
    std::string regno;
    std::string name;
    int cat1;
    int cat2;
    int fat;
    int total_marks;
    double average;
    std::string grade;

    Student();
    Student(std::string r, std::string n, int c1, int c2, int f);

    void computeGrade();
};
