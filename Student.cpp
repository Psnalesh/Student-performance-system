#include "Student.h"

Student::Student() : cat1(0), cat2(0), fat(0), total_marks(0), average(0.0), grade("F") {}

Student::Student(std::string r, std::string n, int c1, int c2, int f) 
    : regno(r), name(n), cat1(c1), cat2(c2), fat(f) {
    computeGrade();
}

void Student::computeGrade() {
    total_marks = cat1 + cat2 + fat;
    // Assuming CAT1(100), CAT2(100), and FAT(100) -> sum out of 300
    // Then weight them or if they are each 100 then average is total / 3
    // By convention if total is say out of 100, we need to adapt.
    // The requirement says "marks range 0-100" and total = CAT1+CAT2+FAT.
    
    // Average
    average = total_marks / 3.0;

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
