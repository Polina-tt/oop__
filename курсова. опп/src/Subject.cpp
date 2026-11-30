#include "Subject.h"
#include <stdexcept>

Subject::Subject(int id, const std::string& name, int credits)
    : id_(id), name_(name), credits_(0) {
    if (id_ <= 0) {
        throw std::invalid_argument("ID дисципліни має бути додатним");
    }
    setName(name);
    setCredits(credits);
}

int Subject::getId() const {
    return id_;
}

const std::string& Subject::getName() const {
    return name_;
}

int Subject::getCredits() const {
    return credits_;
}

void Subject::setName(const std::string& name) {
    if (name.empty()) {
        throw std::invalid_argument("Назва дисципліни не може бути порожньою");
    }
    name_ = name;
}

void Subject::setCredits(int credits) {
    if (credits <= 0 || credits > 30) {
        throw std::invalid_argument("Кількість кредитів має бути в межах 1..30");
    }
    credits_ = credits;
}