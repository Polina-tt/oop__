#ifndef STUDENTGROUP_H
#define STUDENTGROUP_H

#include "Grade.h"
#include "Student.h"
#include <string>
#include <vector>

class StudentGroup {
private:
    std::string groupName_;
    std::vector<Student> students_;

public:
    explicit StudentGroup(const std::string& groupName);

    const std::string& getGroupName() const;
    const std::vector<Student>& getStudents() const;
    void setGroupName(const std::string& groupName);

    bool addStudent(const Student& student);
    bool assignGradeById(int studentId, const Grade& grade);

    const Student* findById(int studentId) const;
    Student* findByIdMutable(int studentId);
    std::vector<const Student*> searchStudents(const std::string& query) const;

    std::vector<Student> getRankedStudents() const;
    void printAllStudents() const;
    void printRanking() const;
};

#endif