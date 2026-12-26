#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>

class Student {
private:
    static int nextId;
    const int id;
    char* name;
    int course;
    int group;
    const int recordBook;

public:
    Student() = delete;
    Student(const char* name, int course, int group, int recordBook);
    Student(const Student& other);
    virtual ~Student();

    Student& operator=(const Student& other) = delete;

    int getId() const;
    const char* getName() const;
    int getCourse() const;
    int getGroup() const;
    int getRecordBook() const;

    void setName(const char* name);
    void setCourse(int course);
    void setGroup(int group);

    virtual double getAverage() const;
    virtual bool hasMarks() const;
    virtual void print(std::ostream& out) const;

    friend std::ostream& operator<<(std::ostream& out, const Student& student);
};

class StudentFirst : public Student {
private:
    int marks[4];

public:
    StudentFirst() = delete;
    StudentFirst(const char* name, int course, int group, int recordBook, const int marks[4]);
    StudentFirst(const StudentFirst& other);

    int getMark(int index) const;
    bool setMark(int index, int value);
    double getFirstAverage() const;

    double getAverage() const override;
    bool hasMarks() const override;
    void print(std::ostream& out) const override;

    friend std::ostream& operator<<(std::ostream& out, const StudentFirst& student);
};

class StudentSecond : public StudentFirst {
private:
    int secondMarks[5];

public:
    StudentSecond() = delete;
    StudentSecond(const char* name, int course, int group, int recordBook,
                  const int firstMarks[4], const int secondMarks[5]);
    StudentSecond(const StudentSecond& other);

    int getSecondMark(int index) const;
    bool setSecondMark(int index, int value);

    double getAverage() const override;
    void print(std::ostream& out) const override;

    friend std::ostream& operator<<(std::ostream& out, const StudentSecond& student);
};

#endif
