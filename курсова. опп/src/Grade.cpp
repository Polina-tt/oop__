#include "Grade.h"
#include <stdexcept>

Grade::Grade(int subjectId, const std::string& subjectName, double value, const std::string& controlType)
    : subjectId_(subjectId), subjectName_(subjectName), value_(0.0), controlType_(controlType) {
    if (subjectId_ <= 0) {
        throw std::invalid_argument("ID дисципліни має бути додатним");
    }
    if (subjectName_.empty()) {
        throw std::invalid_argument("Назва дисципліни не може бути порожньою");
    }
    if (controlType_.empty()) {
        controlType_ = "іспит";
    }
    setValue(value);
}

int Grade::getSubjectId() const {
    return subjectId_;
}

const std::string& Grade::getSubjectName() const {
    return subjectName_;
}

double Grade::getValue() const {
    return value_;
}

const std::string& Grade::getControlType() const {
    return controlType_;
}

void Grade::setValue(double value) {
    if (value < 0.0 || value > 100.0) {
        throw std::invalid_argument("Оцінка має бути в межах від 0 до 100");
    }
    value_ = value;
}