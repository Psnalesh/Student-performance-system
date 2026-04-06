#include "Student.h"

Student::Student() : cat1(0), cat2(0), fat(0), total_marks(0), average(0.0), grade("F") {}

Student::Student(std::string r, std::string n, int c1, int c2, int f) 
    : regno(r), name(n), cat1(c1), cat2(c2), fat(f) {
    computeGrade();
}

void Student::computeGrade() {
    total_marks = cat1 + cat2 + fat;
    // CAT1(50), CAT2(50), and FAT(100) -> sum out of 200
    
    // Average (out of 100)
    average = total_marks / 2.0;

    // Grades based on Average
    if (average >= 90) {
        grade = "A";
    } else if (average >= 75) {
        grade = "B";
    } else if (average >= 50) {
        grade = "C";
    } else {
        grade = "Fail";
    }
}
