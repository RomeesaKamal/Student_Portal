#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User
{
private:
    string username;
    string password;
    string role;
    string name;
    string email;
    string phone;

public:
    User();
    User(string u, string p, string r, string n, string e, string ph);
    virtual ~User();

    bool login(string u, string p);
    bool login(string u, string p, string requiredRole);

    string getRole();
    string getName();
    string getUsername();
    string getEmail();
    string getPhone();
    void setPassword(string p);

    void openProfile();
    void updateProfile();
    virtual void displayProfile() const;

    // ---------- File Handling (Persistence Layer) ----------
    static const string USERS_FILE;

    static bool usernameExists(const string &username);
    static bool authenticate(const string &username, const string &password, User &outUser);
    static bool registerUser(const User &u);
    static bool saveProfileUpdate(const User &u);
    static void listAllUsers(const string &filterRole = "");
};

#endif
