#include "httplib.h"
#include "StudentManager.h"
#include <iostream>

using namespace httplib;

int main() {
    Server svr;
    StudentManager manager("students.json");

    // Serve static files from "public" directory
    auto ret = svr.set_mount_point("/", "./public");
    if (!ret) {
        std::cerr << "The 'public' directory doesn't exist. Please create it." << std::endl;
    }

    // Get all students
    svr.Get("/api/students", [&](const Request& req, Response& res) {
        json j = json::array();
        for (const auto& s : manager.getAllStudents()) {
            j.push_back({
                {"regno", s.regno},
                {"name", s.name},
                {"cat1", s.cat1},
                {"cat2", s.cat2},
                {"fat", s.fat},
                {"total_marks", s.total_marks},
                {"average", s.average},
                {"grade", s.grade}
            });
        }
        res.set_content(j.dump(4), "application/json");
    });

    // Add student
    svr.Post("/api/students", [&](const Request& req, Response& res) {
        try {
            auto j = json::parse(req.body);
            Student s(
                j.value("regno", ""),
                j.value("name", ""),
                j.value("cat1", 0),
                j.value("cat2", 0),
                j.value("fat", 0)
            );
            if (manager.addStudent(s)) {
                res.status = 201; // Created
                res.set_content("{\"success\":true}", "application/json");
            } else {
                res.status = 400; // Bad request
                res.set_content("{\"error\":\"Invalid marks or duplicate RegNo.\"}", "application/json");
            }
        } catch(...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid JSON payload.\"}", "application/json");
        }
    });

    // Update student
    svr.Put("/api/students", [&](const Request& req, Response& res) {
        try {
            auto j = json::parse(req.body);
            if (manager.updateStudent(
                j.value("regno", ""),
                j.value("cat1", 0),
                j.value("cat2", 0),
                j.value("fat", 0)
            )) {
                res.status = 200;
                res.set_content("{\"success\":true}", "application/json");
            } else {
                res.status = 400;
                res.set_content("{\"error\":\"Student not found or invalid marks.\"}", "application/json");
            }
        } catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid JSON\"}", "application/json");
        }
    });

    // Delete student
    svr.Delete("/api/students", [&](const Request& req, Response& res) {
        try {
            auto j = json::parse(req.body);
            if (manager.deleteStudent(j.value("regno", ""))) {
                res.status = 200;
                res.set_content("{\"success\":true}", "application/json");
            } else {
                res.status = 404;
                res.set_content("{\"error\":\"Student not found.\"}", "application/json");
            }
        } catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid JSON\"}", "application/json");
        }
    });

    // Get reports
    svr.Get("/api/reports", [&](const Request& req, Response& res) {
        json j = manager.getReports();
        res.set_content(j.dump(4), "application/json");
    });

    std::cout << "Starting Student Dashboard Server on http://localhost:8085" << std::endl;
    if (!svr.listen("0.0.0.0", 8085)) {
        std::cerr << "Failed to start server on port 8085" << std::endl;
        return 1;
    }
    
    return 0;
}
