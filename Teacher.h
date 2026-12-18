#ifndef TEACHER_H
#define TEACHER_H

#include "User.h"

class Teacher : public User
{
private:
    string employeeID;
    string department;
    string specialization;
    string designation;
    string qualification;

public:
    Teacher();
    Teacher(string u, string p, string n, string e, string ph,
            string empID = "", string dept = "", string specialty = "",
            string title = "", string degree = "");
    string getEmployeeID() const;
    string getDepartment() const;
    string getSpecialization() const;
    string getDesignation() const;
    string getQualification() const;
    void setProfessionalInfo(string empID, string dept, string specialty,
                             string title, string degree);
    void displayProfile() const override;

    void createAssignment();
    void viewPendingAssignments();
    void viewUploadedAssignments();
    void updateAssignmentStatus();
    void updateSolution();
    void uploadMarks();
    void markAttendance();
    void generateResult();
};

#endif
