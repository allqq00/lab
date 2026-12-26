#include "Student.h"
#include <cstring>

int Student::nextId = 1;

Student::Student(const char* nameValue, int courseValue, int groupValue, int recordBookValue)
    : id(nextId++), name(nullptr), course(courseValue), group(groupValue), recordBook(recordBookValue) {
    setName(nameValue);
}

Student::Student(const Student& other)
    : id(nextId++), name(nullptr), course(other.course), group(other.group), recordBook(other.recordBook) {
    setName(other.name);
}

Student::~Student() {
    delete[] name;
}

int Student::getId() const {
    return id;
}

const char* Student::getName() const {
    return name;
}

int Student::getCourse() const {
    return course;
}

int Student::getGroup() const {
    return group;
}

int Student::getRecordBook() const {
    return recordBook;
}

void Student::setName(const char* nameValue) {
    const char* value = nameValue ? nameValue : "";
    char* newName = new char[std::strlen(value) + 1];
    std::strcpy(newName, value);
    delete[] name;
    name = newName;
}

void Student::setCourse(int courseValue) {
    course = courseValue;
}

void Student::setGroup(int groupValue) {
    group = groupValue;
}

double Student::getAverage() const {
    return 0.0;
}

bool Student::hasMarks() const {
    return false;
}

void Student::print(std::ostream& out) const {
    out << "ID: " << id
        << "\nName: " << name
        << "\nCourse: " << course
        << "\nGroup: " << group
        << "\nRecord book number: " << recordBook;
}

std::ostream& operator<<(std::ostream& out, const Student& student) {
    student.print(out);
    return out;
}

StudentFirst::StudentFirst(const char* nameValue, int courseValue, int groupValue,
                           int recordBookValue, const int marksValue[4])
    : Student(nameValue, courseValue, groupValue, recordBookValue) {
    for (int i = 0; i < 4; ++i) {
        marks[i] = marksValue ? marksValue[i] : 0;
    }
}

StudentFirst::StudentFirst(const StudentFirst& other)
    : Student(other) {
    for (int i = 0; i < 4; ++i) {
        marks[i] = other.marks[i];
    }
}

int StudentFirst::getMark(int index) const {
    if (index < 0 || index >= 4) {
        return -1;
    }
    return marks[index];
}

bool StudentFirst::setMark(int index, int value) {
    if (index < 0 || index >= 4) {
        return false;
    }
    marks[index] = value;
    return true;
}

double StudentFirst::getFirstAverage() const {
    int sum = 0;
    for (int i = 0; i < 4; ++i) {
        sum += marks[i];
    }
    return sum / 4.0;
}

double StudentFirst::getAverage() const {
    return getFirstAverage();
}

bool StudentFirst::hasMarks() const {
    return true;
}

void StudentFirst::print(std::ostream& out) const {
    Student::print(out);
    out << "\nFirst session grades: ";
    for (int i = 0; i < 4; ++i) {
        out << marks[i];
        if (i < 3) {
            out << ", ";
        }
    }
    out << "\nAverage grade after the first session: " << getFirstAverage();
}

std::ostream& operator<<(std::ostream& out, const StudentFirst& student) {
    student.print(out);
    return out;
}

StudentSecond::StudentSecond(const char* nameValue, int courseValue, int groupValue,
                             int recordBookValue, const int firstMarks[4], const int secondMarksValue[5])
    : StudentFirst(nameValue, courseValue, groupValue, recordBookValue, firstMarks) {
    for (int i = 0; i < 5; ++i) {
        secondMarks[i] = secondMarksValue ? secondMarksValue[i] : 0;
    }
}

StudentSecond::StudentSecond(const StudentSecond& other)
    : StudentFirst(other) {
    for (int i = 0; i < 5; ++i) {
        secondMarks[i] = other.secondMarks[i];
    }
}

int StudentSecond::getSecondMark(int index) const {
    if (index < 0 || index >= 5) {
        return -1;
    }
    return secondMarks[index];
}

bool StudentSecond::setSecondMark(int index, int value) {
    if (index < 0 || index >= 5) {
        return false;
    }
    secondMarks[index] = value;
    return true;
}

double StudentSecond::getAverage() const {
    int sum = 0;
    for (int i = 0; i < 4; ++i) {
        sum += getMark(i);
    }
    for (int i = 0; i < 5; ++i) {
        sum += secondMarks[i];
    }
    return sum / 9.0;
}

void StudentSecond::print(std::ostream& out) const {
    StudentFirst::print(out);
    out << "\nSecond session grades: ";
    for (int i = 0; i < 5; ++i) {
        out << secondMarks[i];
        if (i < 4) {
            out << ", ";
        }
    }
    out << "\nAverage grade for the year: " << getAverage();
}

std::ostream& operator<<(std::ostream& out, const StudentSecond& student) {
    student.print(out);
    return out;
}
