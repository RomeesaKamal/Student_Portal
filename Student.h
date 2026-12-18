#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User
{
private:
    string registrationNo;
    string department;
    string program;
    string batch;
    string section;
    int currentSemester;

public:
    Student();
    Student(string u, string p, string n, string e, string ph,
            string regNo = "", string dept = "", string prog = "",
            string studentBatch = "", string studentSection = "", int semester = 1);
    string getRegistrationNo() const;
    string getDepartment() const;
    string getProgram() const;
    string getBatch() const;
    string getSection() const;
    int getCurrentSemester() const;
    void setAcademicInfo(string regNo, string dept, string prog,
                         string studentBatch, string studentSection, int semester);
    void displayProfile() const override;

    void viewCourses();
    void viewAssignments();
    void uploadAssignmentSolution();
    void viewAssignmentStatus();
    void viewMarks();
    void viewAttendance();
    void viewResults();

    // ---------- File Handling (Persistence Layer) ----------
    static const string ENROLLMENTS_FILE;
    static const string ASSIGNMENTS_FILE;
    static const string SUBMISSIONS_FILE;
    static const string MARKS_FILE;
    static const string ATTENDANCE_FILE;
};

#endif
