#ifndef GRADE_H
#define GRADE_H

#include <string>

class Grade {
private:
    int subjectId_;
    std::string subjectName_;
    double value_;
    std::string controlType_;

public:
    Grade(int subjectId, const std::string& subjectName, double value, const std::string& controlType = "іспит");

    int getSubjectId() const;
    const std::string& getSubjectName() const;
    double getValue() const;
    const std::string& getControlType() const;

    void setValue(double value);
};

#endif