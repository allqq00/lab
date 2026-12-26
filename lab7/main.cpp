#include <iostream>
#include <iomanip>
#include <vector>
#include "Student.h"

int main() {
    const char* names[15][3] = {
        {"Ivanov Artyom", "Smirnova Darya", "Kuznetsov Maksim"},
        {"Popova Anastasiya", "Vasilyev Kirill", "Sokolova Mariya"},
        {"Petrov Nikita", "Morozova Alisa", "Novikov Egor"},
        {"Fedorova Polina", "Mikhaylov Andrey", "Volkova Ekaterina"},
        {"Solovyov Dmitry", "Lebedeva Viktoriya", "Kozlov Ilya"},
        {"Zaytseva Sofiya", "Pavlov Matvey", "Semyonova Kseniya"},
        {"Golubev Roman", "Vinogradova Yelizaveta", "Bogdanov Mikhail"},
        {"Vorobyova Anna", "Filippov Daniil", "Medvedeva Mariya"},
        {"Alekseev Timur", "Makarova Polina", "Andreyev Vladislav"},
        {"Nikolayeva Arina", "Timofeyev Arseniy", "Orlova Valeriya"},
        {"Sergeyev Igor", "Romanova Anastasiya", "Zakharov Kirill"},
        {"Borisova Darya", "Yakovlev Mikhail", "Grigoryeva Sofiya"},
        {"Gerasimov Pavel", "Krylova Ekaterina", "Osipov Nikita"},
        {"Maksimova Alina", "Danilov Egor", "Frolova Veronika"},
        {"Belyaev Aleksandr", "Komarova Mariya", "Tikhonov Denis"}
    };

    const int firstMarks[15][4] = {
        {8, 7, 9, 8}, {7, 8, 9, 7}, {9, 8, 8, 9}, {6, 8, 7, 8}, {8, 9, 8, 10},
        {7, 7, 8, 9}, {9, 9, 8, 7}, {8, 6, 8, 9}, {10, 9, 8, 9}, {7, 8, 7, 8},
        {8, 8, 9, 7}, {6, 7, 8, 7}, {9, 8, 10, 9}, {7, 9, 8, 8}, {8, 7, 9, 10}
    };

    const int secondStudentFirstMarks[15][4] = {
        {9, 8, 8, 9}, {8, 9, 7, 8}, {8, 9, 10, 8}, {7, 8, 8, 9}, {9, 9, 8, 8},
        {8, 7, 9, 8}, {8, 10, 9, 8}, {7, 8, 9, 8}, {9, 8, 9, 10}, {8, 7, 8, 9},
        {9, 8, 8, 10}, {7, 8, 7, 9}, {10, 9, 8, 9}, {8, 8, 9, 7}, {9, 8, 9, 8}
    };

    const int secondMarks[15][5] = {
        {8, 9, 8, 7, 9}, {9, 8, 8, 9, 7}, {8, 9, 9, 10, 8}, {7, 8, 9, 8, 7}, {9, 8, 10, 9, 9},
        {8, 7, 9, 8, 8}, {9, 9, 8, 10, 9}, {8, 7, 8, 9, 8}, {10, 9, 9, 8, 10}, {7, 8, 8, 9, 7},
        {9, 8, 9, 8, 10}, {8, 7, 8, 7, 9}, {9, 10, 9, 8, 9}, {8, 9, 7, 8, 9}, {9, 8, 10, 9, 8}
    };

 const int groupCount = 15;

    std::vector<Student> basicStudents;
    std::vector<StudentFirst> firstSessionStudents;
    std::vector<StudentSecond> secondSessionStudents;

    basicStudents.reserve(15);
    firstSessionStudents.reserve(15);
    secondSessionStudents.reserve(15);

   for (int i = 0; i < 15; ++i) {
    int group = (i % groupCount) + 1;

    basicStudents.emplace_back(names[i][0], 1, group, 241001 + i * 3);
    firstSessionStudents.emplace_back(names[i][1], 1, group, 241002 + i * 3, firstMarks[i]);
    secondSessionStudents.emplace_back(names[i][2], 1, group, 241003 + i * 3,
                                       secondStudentFirstMarks[i], secondMarks[i]);
}

    Student* students[45];
    int count = 0;

    for (int i = 0; i < 15; ++i) {
        students[count++] = &basicStudents[i];
        students[count++] = &firstSessionStudents[i];
        students[count++] = &secondSessionStudents[i];
    }
int groupNumber;
    std::cout << "Enter group number: ";
    if (!(std::cin >> groupNumber)) {
        std::cout << "Invalid group number.\n";
        return 1;
    }

    bool groupFound = false;
    double firstSessionSum = 0.0;
    int firstSessionCount = 0;
    double yearSum = 0.0;
    int yearCount = 0;

    std::cout << "\n GROUP " << groupNumber << "\n\n";

    for (int i = 0; i < count; ++i) {
        if (students[i]->getGroup() == groupNumber) {
            groupFound = true;
            std::cout << *students[i] << "\n\n";

            StudentFirst* firstStudent = dynamic_cast<StudentFirst*>(students[i]);
            if (firstStudent != nullptr) {
                firstSessionSum += firstStudent->getFirstAverage();
                ++firstSessionCount;
            }

            StudentSecond* secondStudent = dynamic_cast<StudentSecond*>(students[i]);
            if (secondStudent != nullptr) {
                yearSum += secondStudent->getAverage();
                ++yearCount;
            }
        }
    }

    if (!groupFound) {
        std::cout << "There are no students in this group.\n";
        return 0;
    }

    double firstSessionAverage = 0.0;
    double yearAverage = 0.0;

    if (firstSessionCount > 0) {
        firstSessionAverage = firstSessionSum / firstSessionCount;
    }

    if (yearCount > 0) {
        yearAverage = yearSum / yearCount;
    }

    double arraySum = 0.0;
    int arrayCount = 0;

    for (int i = 0; i < count; ++i) {
        if (students[i]->hasMarks()) {
            arraySum += students[i]->getAverage();
            ++arrayCount;
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    if (firstSessionCount > 0) {
        std::cout << "Group average after the first session: "
                  << firstSessionAverage << "\n";
    } else {
        std::cout << "No students completed the first session in this group.\n";
    }

    if (yearCount > 0) {
        std::cout << "Group average after two sessions: "
                  << yearAverage << "\n";
    } else {
        std::cout << "No students completed the second session in this group.\n";
    }

    if (arrayCount > 0) {
        std::cout << "Average for the pointer array: "
                  << arraySum / arrayCount << "\n";
    } else {
        std::cout << "There are no students with grades in the pointer array.\n";
    }

    return 0;
}
