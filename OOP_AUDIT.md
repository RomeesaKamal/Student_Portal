# OOP Audit and Update Notes

## Implemented in this update
- Encapsulation: `User` data members are private; role-specific fields in `Student` and `Teacher` are private.
- Inheritance: `Admin`, `Teacher`, and `Student` continue to inherit from `User`.
- Runtime polymorphism: `User::displayProfile()` is virtual; derived classes override it. `openProfile()` dispatches to the role-specific implementation.
- Constructors: Student and Teacher now support role-specific fields through parameterized constructors.
- Function overloading: `User::login(username, password, requiredRole)` supplements the original two-argument login.
- Standard exceptions: semester and result-grade validation throw `std::invalid_argument`; the console marks-entry path catches invalid marks and reports the error.
- Backward-compatible user storage: old six-field user rows remain readable. New Student rows append registration number, department, program, batch, section, semester. New Teacher rows append employee ID, department, specialization, designation, qualification.
- Qt Admin account add/edit and My Profile screens expose the new academic/professional fields.
- Student submission records now use `Submitted` immediately after upload; teacher pending-review view accepts `Submitted` and legacy `Pending`.

## Still incomplete / recommended next iteration
- `User` remains concrete because the existing console and Qt authentication flows store a `User` value. Therefore, abstraction is not yet implemented as a pure abstract base class.
- Assignment, Submission, and Attendance are still represented by existing file records and Qt/role operations, not separate model classes.
- `ResultCard` still has a legacy summary-oriented model; the Qt assessment engine already stores individual assessment records and calculates weighted results, but the class should be refactored to use course IDs and component marks.
- The Qt GUI could not be compiled in this environment because Qt development libraries are not installed. The console C++ target and a runtime-polymorphism smoke test compile successfully with g++.
