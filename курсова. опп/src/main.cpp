#include "Grade.h"
#include "Student.h"
#include "StudentGroup.h"
#include "Subject.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Помилка: введіть ціле число.\n";
        clearInputBuffer();
    }
}

double readDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        std::cout << "Помилка: введіть коректне число.\n";
        clearInputBuffer();
    }
}

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}

void printSubjects(const std::vector<Subject>& subjects) {
    std::cout << "\n--- Доступні дисципліни ---\n";
    for (const auto& s : subjects) {
        std::cout << "ID " << s.getId() << ": " << s.getName()
                  << " (" << s.getCredits() << " кредитів)\n";
    }
}

const Subject* findSubjectById(const std::vector<Subject>& subjects, int id) {
    for (const auto& s : subjects) {
        if (s.getId() == id) {
            return &s;
        }
    }
    return nullptr;
}

void printStudentDetails(const Student& st) {
    st.printSummary();
    const auto& grades = st.getGrades();
    if (grades.empty()) {
        std::cout << "  Оцінок поки немає.\n";
        return;
    }
    for (const auto& g : grades) {
        std::cout << "  - " << g.getSubjectName() << " [" << g.getControlType()
                  << "]: " << std::fixed << std::setprecision(1) << g.getValue() << "\n";
    }
}

void seedDemoData(StudentGroup& group, std::vector<Subject>& subjects) {
    subjects.emplace_back(1, "ООП", 5);
    subjects.emplace_back(2, "Архітектура комп'ютерних систем", 4);
    subjects.emplace_back(3, "Документообіг", 4);

    group.addStudent(Student(101, "Коваленко Олена", "КН-201"));
    group.addStudent(Student(102, "Мельник Андрій", "КН-202"));
    group.addStudent(Student(103, "Шевченко Марія", "КН-203"));

    group.assignGradeById(101, Grade(1, "ООП", 92.5, "іспит"));
    group.assignGradeById(101, Grade(2, "Архітектура комп'ютерних систем", 88.0, "залік"));

    group.assignGradeById(102, Grade(1, "ООП", 95.0, "іспит"));
    group.assignGradeById(102, Grade(2, "Архітектура комп'ютерних систем", 94.0, "залік"));

    group.assignGradeById(103, Grade(1, "ООП", 84.0, "іспит"));
}

} // namespace

int main() {
    try {
        std::string groupName = readLine("Введіть назву групи (наприклад, КН-21): ");
        if (groupName.empty()) {
            groupName = "КН-21";
        }

        StudentGroup group(groupName);
        std::vector<Subject> subjects;
        seedDemoData(group, subjects);

        bool running = true;
        while (running) {
            std::cout << "\n================ МЕНЮ (" << group.getGroupName() << ") ================\n"
                      << "1. Додати студента\n"
                      << "2. Виставити оцінку студенту\n"
                      << "3. Пошук студента (за ID, заліковкою або ПІБ)\n"
                      << "4. Показати список усіх студентів і оцінки\n"
                      << "5. Сформувати рейтинг успішності\n"
                      << "6. Показати список дисциплін\n"
                      << "0. Вихід\n"
                      << "==================================================\n";

            int choice = readInt("Оберіть пункт меню: ");

            switch (choice) {
                case 1: {
                    int id = readInt("Введіть ID студента (додатне число): ");
                    std::string name = readLine("Введіть ПІБ студента: ");
                    std::string book = readLine("Введіть номер залікової книжки: ");

                    Student st(id, name, book);
                    if (group.addStudent(st)) {
                        std::cout << "Студента успішно додано.\n";
                    } else {
                        std::cout << "Помилка: студент з таким ID або номером заліковки вже існує.\n";
                    }
                    break;
                }
                case 2: {
                    if (group.getStudents().empty()) {
                        std::cout << "У групі ще немає студентів.\n";
                        break;
                    }
                    int studentId = readInt("Введіть ID студента: ");
                    if (group.findById(studentId) == nullptr) {
                        std::cout << "Студента з таким ID не знайдено.\n";
                        break;
                    }
                    printSubjects(subjects);
                    int subjId = readInt("Введіть ID дисципліни: ");
                    const Subject* subj = findSubjectById(subjects, subjId);
                    if (subj == nullptr) {
                        std::cout << "Дисципліну з таким ID не знайдено.\n";
                        break;
                    }
                    double value = readDouble("Введіть оцінку (0..100): ");
                    std::string control = readLine("Введіть тип контролю (іспит/залік/лаб): ");
                    if (control.empty()) {
                        control = "іспит";
                    }

                    Grade g(subj->getId(), subj->getName(), value, control);
                    if (group.assignGradeById(studentId, g)) {
                        std::cout << "Оцінку виставлено.\n";
                    }
                    break;
                }
                case 3: {
                    std::string query = readLine("Введіть ID, номер заліковки або фрагмент ПІБ: ");
                    auto results = group.searchStudents(query);
                    if (results.empty()) {
                        std::cout << "Нічого не знайдено.\n";
                    } else {
                        std::cout << "\nЗнайдено студентів (" << results.size() << "):\n";
                        for (const Student* st : results) {
                            printStudentDetails(*st);
                        }
                    }
                    break;
                }
                case 4: {
                    if (group.getStudents().empty()) {
                        std::cout << "Список студентів порожній.\n";
                        break;
                    }
                    std::cout << "\n=== Усі студенти групи " << group.getGroupName() << " ===\n";
                    for (const auto& st : group.getStudents()) {
                        printStudentDetails(st);
                    }
                    break;
                }
                case 5: {
                    group.printRanking();
                    break;
                }
                case 6: {
                    printSubjects(subjects);
                    break;
                }
                case 0: {
                    running = false;
                    std::cout << "Роботу завершено.\n";
                    break;
                }
                default: {
                    std::cout << "Невідомий пункт меню. Спробуйте ще раз.\n";
                    break;
                }
            }
        }
    } catch (const std::exception& ex) {
        std::cerr << "Помилка: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}