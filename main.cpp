#include <iostream>
#include <string>
using namespace std;

class User
{
protected:
    string username;
    string password;
    string role;
    string name;

public:
    User()
    {
        username = "";
        password = "";
        role = "";
        name = "";
    }
    User(string u, string p, string r, string n)
    {
        username = u;
        password = p;
        role = r;
        name = n;
    }
    bool login(string u, string p)
    {
        return (username == u && password == p);
    }
    string getRole()
    {
        return role;
    }
    string getName()
    {
        return name;
    }
};

class Admin : public User
{
public:
    void adminDashboard()
    {
    }
    // Student Management
    void addStudent(string StudentId);
    void updateStudent(string StudentId);
    void viewStudent(string StudentId);
    void removeStudent(string StudentId);
    void searchStudent(string StudentId);

    // Teacher Management
    void addTeacher(string TeacherId);
    void updateTeacher(string TeacherId);
    void viewTeacher(string TeacherId);
    void removeTeacher(string TeacherId);
    void searchTeacher(string TeacherId);

    // Course Management
    void addCourse(int CourseId);
    void updateCourse(int CourseId);
    void removeCourse(int CourseId);
    // course assignment
    void assignTeacherToCourse(string teacherID, string courseCode);
    void enrollStudentInCourse(string registrationNo, string courseCode);
    // Result Management
    void viewStudentResult(int StudentId);
};

class Teacher : public User
{
protected:
    string employeeID;
    string designation;

public:
    void teacherDashboard()
    {
    }
};

class Student : public User
{
protected:
    string registrationNo;
    string department;
    int semester;

public:
    void studentDashboard()
    {
    }
};

class Course
{
private:
    int courseID;
    string courseCode;
    string courseName;
    int creditHours;
    string teacherID;

public:
    Course()
    {
        courseID = 0;
        courseCode = "";
        courseName = "";
        creditHours = 0;
        teacherID = "";
    }
    Course(int id, string code, string name, int hours, string teacher)
    {
        courseID = id;
        courseCode = code;
        courseName = name;
        creditHours = hours;
        teacherID = teacher;
    }
    void setCourseID(int id)
    {
        courseID = id;
    }
    void setCourseCode(string code)
    {
        courseCode = code;
    }
    void setCourseName(string name)
    {
        courseName = name;
    }
    void setCreditHours(int hours)
    {
        creditHours = hours;
    }
    void displayCourseDetails()
    {
        cout << "Course ID: " << courseID << endl;
        cout << "Course Code: " << courseCode << endl;
        cout << "Course Name: " << courseName << endl;
        cout << "Credit Hours: " << creditHours << endl;
        cout << "Teacher ID: " << teacherID << endl;
    }
};

class Attendence
{
private:
    string registrationNo;
    string courseCode;
    int totalClasses;
    int attendedClasses;

public:
    Attendence()
    {
        registrationNo = "";
        courseCode = "";
        totalClasses = 0;
        attendedClasses = 0;
    }
    Attendence(string regNo, string code, int total, int attended)
    {
        registrationNo = regNo;
        courseCode = code;
        totalClasses = total;
        attendedClasses = attended;
    }
    // Setters
    void setRegistrationNo(string regNo);
    void setCourseCode(string code);
    void setTotalClasses(int total);
    void setAttendedClasses(int attended);
    // Getters
    string getRegistrationNo();
    string getCourseCode();
    int getTotalClasses();
    int getAttendedClasses();
    // calculation
    float calculateAttendancePercentage();
    // Display
    void displayAttendanceDetails();
};

class Assessment
{
private:
    string assessmentType;
    int totalMarks;
    int obtainedMarks;

public:
    Assessment()
    {
        assessmentType = "";
        totalMarks = 0;
        obtainedMarks = 0;
    }
    Assessment(string type, int total, int obtained)
    {
        assessmentType = type;
        totalMarks = total;
        obtainedMarks = obtained;
    }
    // Setters
    void setAssessmentType(string type);
    void setTotalMarks(int total);
    void setObtainedMarks(int obtained);
    // Getters
    string getAssessmentType();
    int getTotalMarks();
    float getObtainedMarks();
    // calculation
    float calculateMarks();
    // Display
    void displayAssessmentDetails();
};

class ResultCard
{
private:
    string registrationNo;
    string studentName;
    int semester;
    float totalMarks;
    float obtainedMarks;
    float percentage;
    float GPA;

public:
    // Constructors
    ResultCard();
    ResultCard(string regNo, string name, int sem);

    // Setters
    void setRegistrationNo(string regNo);
    void setStudentName(string name);
    void setSemester(int sem);

    // Getters
    string getRegistrationNo();
    string getStudentName();
    int getSemester();

    // Calculations
    float calculateTotalMarks();
    float calculateObtainedMarks();
    float calculatePercentage();
    float calculateGPA();

    // Display
    void displayResultCard();
};

class Portal
{
private:
    string currentUserName;
    string currentUserRole;
    bool sessionActive;

    bool authenticateUser(string inputUsername, string inputPassword)
    {
    }

public:
    Portal()
    {
        currentUserName = "";
        currentUserRole = "";
        sessionActive = false;
    }
    void loginMenu();
    void identifyUserRole();
    void displayDashboard();
    void manageSession();
    void logout();
};

int main()
{
    cout << "Welcome to the University Management System!" << endl;
    return 0;
}