#include "Student.h"
#include <iomanip>
#include <iostream>
#include <numeric>
#include <stdexcept>

Student::Student(int id, const std::string& fullName, const std::string& recordBook)
    : id_(id), fullName_(fullName), recordBook_(recordBook) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID студента має бути додатним");
    }
    setFullName(fullName);
    setRecordBook(recordBook);
}

int Student::getId() const {
    return id_;
}

const std::string& Student::getFullName() const {
    return fullName_;
}

const std::string& Student::getRecordBook() const {
    return recordBook_;
}

const std::vector<Grade>& Student::getGrades() const {
    return grades_;
}

void Student::setFullName(const std::string& fullName) {
    if (fullName.empty()) {
        throw std::invalid_argument("ПІБ студента не може бути порожнім");
    }
    fullName_ = fullName;
}

void Student::setRecordBook(const std::string& recordBook) {
    if (recordBook.empty()) {
        throw std::invalid_argument("Номер залікової книжки не може бути порожнім");
    }
    recordBook_ = recordBook;
}

void Student::addGrade(const Grade& grade) {
    grades_.push_back(grade);
}

double Student::getAverageGrade() const {
    if (grades_.empty()) {
        return 0.0;
    }

    double sum = std::accumulate(
        grades_.begin(),
        grades_.end(),
        0.0,
        [](double acc, const Grade& g) { return acc + g.getValue(); }
    );

    return sum / static_cast<double>(grades_.size());
}

void Student::printSummary() const {
    std::cout << "[" << id_ << "] " << fullName_
              << " | Заліковка: " << recordBook_
              << " | Оцінок: " << grades_.size()
              << " | Середній бал: " << std::fixed << std::setprecision(2) << getAverageGrade()
              << "\n";
}