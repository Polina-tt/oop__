#ifndef SUBJECT_H
#define SUBJECT_H

#include <string>

class Subject {
private:
    int id_;
    std::string name_;
    int credits_;

public:
    Subject(int id, const std::string& name, int credits = 5);

    int getId() const;
    const std::string& getName() const;
    int getCredits() const;

    void setName(const std::string& name);
    void setCredits(int credits);
};

#endif