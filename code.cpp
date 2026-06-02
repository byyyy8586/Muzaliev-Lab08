#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

struct Student {
    std::string recordBook;
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string discipline;
    int score100;
    std::string grade;
};

bool compareStudents(const Student& a, const Student& b) {
    return a.score100 > b.score100;
}

int main() {
    std::vector<Student> students;
    std::ifstream file("results.txt");

    if (!file.is_open()) {
        std::cerr << "Помилка: не вдалося відкрити файл!" << std::endl;
        return 1;
    }

    Student s;
    int totalStudents = 0;
    double totalScore = 0.0;

    while (file >> s.recordBook >> s.surname >> s.name >> s.patronymic >> 
                  s.discipline >> s.score100 >> s.grade) {
        students.push_back(s);
        totalScore += s.score100;
        totalStudents++;
    }
    file.close();

    if (students.empty()) {
        std::cout << "Файл порожній." << std::endl;
        return 0;
    }

    std::sort(students.begin(), students.end(), compareStudents);

    // Визначаємо кількість студентів для виведення (топ-5 + всі з однаковою оцінкою)
    size_t outputCount = 5;
    if (students.size() > 5) {
        int fifthScore = students[4].score100;
        while (outputCount < students.size() && students[outputCount].score100 == fifthScore) {
            outputCount++;
        }
    }

    // Вивід
    std::cout << "Кількість студентів у файлі: " << totalStudents << std::endl;
    std::cout << "Сумарний бал усіх студентів: " << totalScore << std::endl << std::endl;

    std::cout << "=== ТОП " << outputCount << " НАЙКРАЩИХ СТУДЕНТІВ ===\n\n";

    for (size_t i = 0; i < outputCount && i < students.size(); ++i) {
        const auto& st = students[i];
        std::cout << i + 1 << ". " << st.surname << " " << st.name << " " << st.patronymic
                  << " (Зал. №" << st.recordBook << ")\n"
                  << "   Дисципліна: " << st.discipline 
                  << " | Оцінка: " << st.score100 << " (" << st.grade << ")\n\n";
    }

    std::cout << "Програма завершена." << std::endl;

    return 0;
}