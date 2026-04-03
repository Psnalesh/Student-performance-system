#include "StudentManager.h"
#include <fstream>
#include <iostream>
#include <map>

StudentManager::StudentManager(std::string file) : filename(file) {
    loadFromFile();
}

void StudentManager::loadFromFile() {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) return;
    try {
        json j;
        inFile >> j;
        students.clear();
        for (auto& item : j) {
            Student s;
            s.regno = item.value("regno", "");
            s.name = item.value("name", "");
            s.cat1 = item.value("cat1", 0);
            s.cat2 = item.value("cat2", 0);
            s.fat = item.value("fat", 0);
            s.computeGrade();
            students.push_back(s);
        }
    } catch (...) {
        // File might be empty or corrupted
    }
    inFile.close();
}

void StudentManager::saveToFile() {
    json j = json::array();
    for (const auto& s : students) {
        j.push_back({
            {"regno", s.regno},
            {"name", s.name},
            {"cat1", s.cat1},
            {"cat2", s.cat2},
            {"fat", s.fat},
            {"total", s.total_marks},
            {"average", s.average},
            {"grade", s.grade}
        });
    }
    std::ofstream outFile(filename);
    outFile << j.dump(4); // pretty print
    outFile.close();
}

bool StudentManager::addStudent(const Student& s) {
    if (s.cat1 < 0 || s.cat1 > 100 || s.cat2 < 0 || s.cat2 > 100 || s.fat < 0 || s.fat > 100) return false;
    
    if (searchStudent(s.regno) != nullptr) return false; // Duplicate
    
    Student newS = s;
    newS.computeGrade();
    students.push_back(newS);
    saveToFile();
    return true;
}

bool StudentManager::updateStudent(const std::string& regno, int cat1, int cat2, int fat) {
    if (cat1 < 0 || cat1 > 100 || cat2 < 0 || cat2 > 100 || fat < 0 || fat > 100) return false;
    for (auto& s : students) {
        if (s.regno == regno) {
            s.cat1 = cat1;
            s.cat2 = cat2;
            s.fat = fat;
            s.computeGrade();
            saveToFile();
            return true;
        }
    }
    return false;
}

bool StudentManager::deleteStudent(const std::string& regno) {
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->regno == regno) {
            students.erase(it);
            saveToFile();
            return true;
        }
    }
    return false;
}

Student* StudentManager::searchStudent(const std::string& regno) {
    for (auto& s : students) {
        if (s.regno == regno) return &s;
    }
    return nullptr;
}

std::vector<Student> StudentManager::getAllStudents() {
    return students;
}

json StudentManager::getReports() {
    json report;
    if (students.empty()) {
        report["highest_total"] = 0;
        report["lowest_total"] = 0;
        report["average_total"] = 0.0;
        report["toppers"] = json::array();
        report["grades"] = {{"A", 0}, {"B", 0}, {"C", 0}, {"Fail", 0}};
        return report;
    }

    int highest = -1;
    int lowest = 1000;
    int sum = 0;
    
    std::map<std::string, int> gradesCount = {{"A", 0}, {"B", 0}, {"C", 0}, {"Fail", 0}};

    for (const auto& s : students) {
        if (s.total_marks > highest) highest = s.total_marks;
        if (s.total_marks < lowest) lowest = s.total_marks;
        sum += s.total_marks;
        gradesCount[s.grade]++;
    }

    json toppers = json::array();
    for (const auto& s : students) {
        if (s.total_marks == highest) {
            toppers.push_back(s.name + " (" + s.regno + ")");
        }
    }

    report["highest_total"] = highest;
    report["lowest_total"] = lowest;
    report["average_total"] = (double)sum / students.size();
    report["toppers"] = toppers;
    report["grades"] = gradesCount;
    
    return report;
}
