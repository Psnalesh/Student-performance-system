#pragma once
#include <vector>
#include <string>
#include "Student.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class StudentManager {
private:
    std::vector<Student> students;
    std::string filename;

public:
    StudentManager(std::string file);
    
    void loadFromFile();
    void saveToFile();
    
    bool addStudent(const Student& s);
    bool updateStudent(const std::string& regno, int cat1, int cat2, int fat);
    bool deleteStudent(const std::string& regno);
    Student* searchStudent(const std::string& regno);
    
    std::vector<Student> getAllStudents();
    
    json getReports();
};
