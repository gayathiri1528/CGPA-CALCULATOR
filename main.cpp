#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string name;
    double gradePoint;
    double credits;
};

struct Semester {
    vector<Course> courses;
    double totalCredits = 0.0;
    double totalWeightedPoints = 0.0;
    double gpa = 0.0;
};

double readNumber(const string& prompt, double minimum, double maximum) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a value between "
             << minimum << " and " << maximum << ".\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int readInteger(const string& prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;
        if (cin >> value && value >= minimum && value <= maximum) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a whole number between "
             << minimum << " and " << maximum << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readCourseName(int courseNumber) {
    string name;

    while (true) {
        cout << "Enter name of course " << courseNumber << ": ";
        getline(cin, name);

        if (!name.empty()) {
            return name;
        }

        cout << "Course name cannot be empty. Please try again.\n";
    }
}

Semester enterSemester(int semesterNumber) {
    Semester semester;

    cout << "\n========== SEMESTER " << semesterNumber << " ==========\n";
    int courseCount = readInteger("Enter number of courses (1-20): ", 1, 20);

    for (int i = 1; i <= courseCount; ++i) {
        cout << "\nCourse " << i << '\n';

        Course course;
        course.name = readCourseName(i);
        course.gradePoint = readNumber("Enter grade point (0-10): ", 0.0, 10.0);
        course.credits = readNumber("Enter credit hours (greater than 0, up to 10): ",
                                    0.01, 10.0);

        semester.totalCredits += course.credits;
        semester.totalWeightedPoints += course.gradePoint * course.credits;
        semester.courses.push_back(course);
    }

    semester.gpa = semester.totalWeightedPoints / semester.totalCredits;
    return semester;
}

void displaySemesterReport(const Semester& semester, int semesterNumber) {
    cout << "\n-------------- SEMESTER " << semesterNumber << " REPORT --------------\n";
    cout << left << setw(5) << "No."
         << setw(28) << "Course"
         << right << setw(12) << "Grade"
         << setw(12) << "Credits" << '\n';
    cout << string(57, '-') << '\n';

    for (size_t i = 0; i < semester.courses.size(); ++i) {
        const Course& course = semester.courses[i];
        cout << left << setw(5) << i + 1
             << setw(28) << course.name.substr(0, 26)
             << right << setw(12) << course.gradePoint
             << setw(12) << course.credits << '\n';
    }

    cout << string(57, '-') << '\n';
    cout << "Total credits       : " << semester.totalCredits << '\n';
    cout << "Weighted grade points: " << semester.totalWeightedPoints << '\n';
    cout << "Semester GPA        : " << semester.gpa << '\n';
}

void displayFinalReport(const vector<Semester>& semesters) {
    double grandCredits = 0.0;
    double grandWeightedPoints = 0.0;

    cout << "\n================ OVERALL ACADEMIC REPORT ================\n";

    for (size_t i = 0; i < semesters.size(); ++i) {
        displaySemesterReport(semesters[i], static_cast<int>(i + 1));
        grandCredits += semesters[i].totalCredits;
        grandWeightedPoints += semesters[i].totalWeightedPoints;
    }

    double cgpa = grandWeightedPoints / grandCredits;

    cout << "\n================ CGPA SUMMARY ================\n";
    cout << "Number of semesters : " << semesters.size() << '\n';
    cout << "Total credits       : " << grandCredits << '\n';
    cout << "Total grade points  : " << grandWeightedPoints << '\n';
    cout << "Overall CGPA        : " << cgpa << " / 10.00\n";
    cout << "================================================\n";
}

int main() {
    cout << fixed << setprecision(2);

    cout << "=============================================\n";
    cout << "             CGPA CALCULATOR\n";
    cout << "=============================================\n";
    cout << "This program calculates semester GPA and\n";
    cout << "cumulative CGPA using course credits.\n";

    int semesterCount = readInteger("\nEnter number of semesters (1-12): ", 1, 12);

    vector<Semester> semesters;
    semesters.reserve(semesterCount);

    for (int i = 1; i <= semesterCount; ++i) {
        semesters.push_back(enterSemester(i));
    }

    displayFinalReport(semesters);

    cout << "\nNote: This calculator uses a 10-point grade scale.\n";
    cout << "Check your institution's grading rules before using the result.\n";

    return 0;
}
