#include "StudentGroup.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>

StudentGroup::StudentGroup(const std::string& groupName) : groupName_(groupName) {
    setGroupName(groupName);
}

const std::string& StudentGroup::getGroupName() const {
    return groupName_;
}

const std::vector<Student>& StudentGroup::getStudents() const {
    return students_;
}

void StudentGroup::setGroupName(const std::string& groupName) {
    if (groupName.empty()) {
        throw std::invalid_argument("Назва групи не може бути порожньою");
    }
    groupName_ = groupName;
}

bool StudentGroup::addStudent(const Student& student) {
    for (const auto& existing : students_) {
        if (existing.getId() == student.getId() ||
            existing.getRecordBook() == student.getRecordBook()) {
            return false;
        }
    }
    students_.push_back(student);
    return true;
}

bool StudentGroup::assignGradeById(int studentId, const Grade& grade) {
    Student* st = findByIdMutable(studentId);
    if (st == nullptr) {
        return false;
    }
    st->addGrade(grade);
    return true;
}

const Student* StudentGroup::findById(int studentId) const {
    for (const auto& st : students_) {
        if (st.getId() == studentId) {
            return &st;
        }
    }
    return nullptr;
}

Student* StudentGroup::findByIdMutable(int studentId) {
    for (auto& st : students_) {
        if (st.getId() == studentId) {
            return &st;
        }
    }
    return nullptr;
}

std::vector<const Student*> StudentGroup::searchStudents(const std::string& query) const {
    std::vector<const Student*> matches;
    if (query.empty()) {
        return matches;
    }

    for (const auto& st : students_) {
        bool nameMatch = st.getFullName().find(query) != std::string::npos;
        bool bookMatch = st.getRecordBook().find(query) != std::string::npos;
        bool idMatch = std::to_string(st.getId()) == query;
        if (nameMatch || bookMatch || idMatch) {
            matches.push_back(&st);
        }
    }
    return matches;
}

std::vector<Student> StudentGroup::getRankedStudents() const {
    std::vector<Student> ranked = students_;
    std::sort(ranked.begin(), ranked.end(), [](const Student& a, const Student& b) {
        if (a.getAverageGrade() != b.getAverageGrade()) {
            return a.getAverageGrade() > b.getAverageGrade();
        }
        return a.getFullName() < b.getFullName();
    });
    return ranked;
}

void StudentGroup::printAllStudents() const {
    std::cout << "\n=== Група: " << groupName_ << " (студентів: " << students_.size() << ") ===\n";
    if (students_.empty()) {
        std::cout << "Список студентів порожній.\n";
        return;
    }
    for (const auto& st : students_) {
        st.printSummary();
    }
}

void StudentGroup::printRanking() const {
    std::cout << "\n=== Рейтинг успішності — група " << groupName_ << " ===\n";
    std::vector<Student> ranked = getRankedStudents();
    if (ranked.empty()) {
        std::cout << "Немає даних для формування рейтингу.\n";
        return;
    }

    for (std::size_t i = 0; i < ranked.size(); ++i) {
        std::cout << (i + 1) << ". " << ranked[i].getFullName()
                  << " (" << ranked[i].getRecordBook() << ")"
                  << " — середній бал: " << std::fixed << std::setprecision(2)
                  << ranked[i].getAverageGrade() << "\n";
    }
}