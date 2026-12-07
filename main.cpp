
#include <iostream>
#include <string>
using namespace std;

// ================= USER =================

class User
{
protected:
    string username;
    string password;
    string role;
    string name;

public:
    User();
    User(string u, string p, string r, string n);

    bool login(string u, string p);
    string getRole();
    string getName();
};

// ================= ADMIN =================

class Admin : public User
{
public:
    void adminDashboard();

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

    // Course Assignment
    void assignTeacherToCourse(string teacherID, string courseCode);
    void enrollStudentInCourse(string registrationNo, string courseCode);

    // Result Management
    void viewStudentResult(int StudentId);
};

// ================= TEACHER =================

class Teacher : public User
{
protected:
    string employeeID;
    string designation;

public:
    void teacherDashboard();

    // Assignment Management
    void uploadAssignment();
    void updateAssignment(int assignmentID);
    void viewAssignments();

    // Marks Management
    void addStudentMarks(string registrationNo);
    void uploadMarks();
};

// ================= STUDENT =================

class Student : public User
{
protected:
    string registrationNo;
    string department;
    int semester;

public:
    void studentDashboard();

    // Assignment
    void viewAssignments();
    void viewAssignmentDeadline();

    // Marks
    void viewMarks();
    void viewResult();

    // Notifications
    void viewNotifications();
    void markNotificationAsRead(int notificationID);
};

// ================= COURSE =================

class Course
{
private:
    int courseID;
    string courseCode;
    string courseName;
    int creditHours;
    string teacherID;

public:
    Course();
    Course(int id, string code, string name, int hours, string teacher);

    void setCourseID(int id);
    void setCourseCode(string code);
    void setCourseName(string name);
    void setCreditHours(int hours);

    void displayCourseDetails();
};

// ================= ATTENDANCE =================

class Attendence
{
private:
    string registrationNo;
    string courseCode;
    int totalClasses;
    int attendedClasses;

public:
    Attendence();
    Attendence(string regNo, string code, int total, int attended);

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

    // Calculation
    float calculateAttendancePercentage();

    // Display
    void displayAttendanceDetails();
};

// ================= ASSESSMENT =================

class Assessment
{
private:
    string assessmentType;
    int totalMarks;
    int obtainedMarks;

public:
    Assessment();
    Assessment(string type, int total, int obtained);

    // Setters
    void setAssessmentType(string type);
    void setTotalMarks(int total);
    void setObtainedMarks(int obtained);

    // Getters
    string getAssessmentType();
    int getTotalMarks();
    float getObtainedMarks();

    // Calculation
    float calculateMarks();

    // Display
    void displayAssessmentDetails();
};

// ================= RESULT CARD =================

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

// ================= ASSIGNMENT =================

class Assignment
{
private:
    int assignmentID;
    string assignmentTitle;
    string courseCode;
    string description;
    string uploadDate;
    string deadline;
    bool reminderSent;

public:
    Assignment();
    Assignment(int id, string title, string code,
               string desc, string upload, string dueDate);

    // Setters
    void setAssignmentID(int id);
    void setAssignmentTitle(string title);
    void setCourseCode(string code);
    void setDescription(string desc);
    void setDeadline(string dueDate);

    // Getters
    int getAssignmentID();
    string getAssignmentTitle();
    string getCourseCode();
    string getDeadline();

    // Assignment Operations
    void uploadAssignment();
    void updateAssignment();
    void displayAssignment();

    // Reminder
    bool getReminderStatus();
    void setReminderStatus(bool status);
};

// ================= NOTIFICATION =================

class Notification
{
private:
    int notificationID;
    string registrationNo;
    string notificationMessage;
    string notificationType;
    string notificationDate;
    bool isRead;

public:
    Notification();
    Notification(int id, string regNo, string message,
                 string type, string date);

    // Setters
    void setNotification(string message);
    void setNotificationType(string type);
    void setNotificationDate(string date);
    void markAsRead();

    // Getters
    int getNotificationID();
    string getRegistrationNo();
    string getNotificationMessage();
    string getNotificationType();
    bool getStatus();

    // Display
    void displayNotification();
};

// ================= NOTIFICATION MANAGER =================

class NotificationManager
{
public:
    // Assignment Notification
    void notifyNewAssignment(string courseCode);

    // Marks Notification
    void notifyMarksUploaded(string registrationNo);

    // Deadline Reminder
    void notifyDeadlineReminder(int assignmentID);

    // Check deadlines and send reminders
    void checkAssignmentDeadlines();

    // Student Notifications
    void showStudentNotifications(string registrationNo);
};

// ================= PORTAL =================

class Portal
{
private:
    string currentUserName;
    string currentUserRole;
    bool sessionActive;

    bool authenticateUser(string inputUsername,
                          string inputPassword);

public:
    Portal();

    void loginMenu();
    void identifyUserRole();
    void displayDashboard();
    void manageSession();
    void logout();
};

// ================= MAIN =================

int main()
{
    cout << "Welcome to the Student Portal!" << endl;

    return 0;
}
