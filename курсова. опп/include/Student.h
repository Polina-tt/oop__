#ifndef STUDENT_H
#define STUDENT_H

#include "Grade.h"
#include <string>
#include <vector>

class Student {
private:
    int id_;
    std::string fullName_;
    std::string recordBook_;
    std::vector<Grade> grades_;

public:
    Student(int id, const std::string& fullName, const std::string& recordBook);

    int getId() const;
    const std::string& getFullName() const;
    const std::string& getRecordBook() const;
    const std::vector<Grade>& getGrades() const;

    void setFullName(const std::string& fullName);
    void setRecordBook(const std::string& recordBook);

    void addGrade(const Grade& grade);
    double getAverageGrade() const;
    void printSummary() const;
};

#endif