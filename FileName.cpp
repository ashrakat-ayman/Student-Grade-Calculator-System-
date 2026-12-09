#include <iostream>
#include <string>

using namespace std;

int main() {
    const double PASSING_MARK = 50.0;
    int choice;

    double lastAverage = 0.0;
    char lastGrade = 'F';
    bool hasCalculated = false;

    cout << "===============================================" << endl;
    cout << "   Welcome to  Student Grade Calculator System  " << endl;
    cout << "===============================================" << endl;

    do {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. Calculate Grades for Multiple Students" << endl;
        cout << "2. Calculate Average for One Student (2 Subjects)" << endl;
        cout << "3. View Last Calculation Summary & Honor Status" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice (1-4): ";
        cin >> choice;

        if (cin.fail() || choice < 1 || choice > 4) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid menu choice! Please enter a number between 1 and 4." << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            int numStudents;
            cout << "Enter number of students: ";
            cin >> numStudents;

            while (cin.fail() || numStudents <= 0) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid number of students! Enter a positive integer: ";
                cin >> numStudents;
            }

            double totalClassAverage = 0.0;

            for (int i = 1; i <= numStudents; i++) {
                string studentName;
                double mark1, mark2, mark3;

                cin.ignore(10000, '\n');
                cout << "\nEnter name for student #" << i << ": ";
                getline(cin, studentName);

                cout << "Enter 3 marks (0 - 100) separated by spaces: ";
                cin >> mark1 >> mark2 >> mark3;

                while (cin.fail() || mark1 < 0 || mark1 > 100 ||
                    mark2 < 0 || mark2 > 100 ||
                    mark3 < 0 || mark3 > 100) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Invalid marks! All marks must be between 0 and 100. Try again: ";
                    cin >> mark1 >> mark2 >> mark3;
                }

                double sum = mark1 + mark2 + mark3;
                double average = sum / 3.0;
                totalClassAverage += average;

                char grade;
                if (average >= 90.0) grade = 'A';
                else if (average >= 80.0) grade = 'B';
                else if (average >= 70.0) grade = 'C';
                else if (average >= PASSING_MARK) grade = 'D';
                else grade = 'F';

                cout << "Student: " << studentName
                    << " | Total: " << sum
                    << " | Average: " << average
                    << "% | Grade: " << grade << endl;

                if (average >= PASSING_MARK && mark1 >= 35.0 && mark2 >= 35.0 && mark3 >= 35.0) {
                    cout << "Status: Passed" << endl;
                    if (average >= 85.0 || grade == 'A') {
                        cout << "Remarks: Excellent performance!" << endl;
                    }
                }
                else {
                    cout << "Status: Failed" << endl;
                }

                lastAverage = average;
                lastGrade = grade;
                hasCalculated = true;
            }

            double classAvg = totalClassAverage / numStudents;
            cout << "\nOverall Average for " << numStudents << " student(s): " << classAvg << "%" << endl;
            break;
        }
        case 2: {
            string studentName;
            double mark1, mark2;

            cin.ignore(10000, '\n');
            cout << "\nEnter student name: ";
            getline(cin, studentName);

            cout << "Enter 2 marks (0 - 100) separated by spaces: ";
            cin >> mark1 >> mark2;

            while (cin.fail() || mark1 < 0 || mark1 > 100 || mark2 < 0 || mark2 > 100) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid marks! Enter again: ";
                cin >> mark1 >> mark2;
            }

            double average = (mark1 + mark2) / 2.0;
            char grade;
            if (average >= 90.0) grade = 'A';
            else if (average >= 80.0) grade = 'B';
            else if (average >= 70.0) grade = 'C';
            else if (average >= PASSING_MARK) grade = 'D';
            else grade = 'F';

            cout << "Student: " << studentName
                << " | Average: " << average
                << "% | Grade: " << grade << endl;
            cout << "Status: " << (average >= PASSING_MARK ? "Passed" : "Failed") << endl;

            lastAverage = average;
            lastGrade = grade;
            hasCalculated = true;
            break;
        }
        case 3: {
            if (!hasCalculated) {
                cout << "No calculation done yet!" << endl;
            }
            else {
                cout << "\n--- Last Calculation Summary ---" << endl;
                cout << "Last Average: " << lastAverage << "%" << endl;
                cout << "Last Grade: " << lastGrade << endl;
                if (lastAverage >= 85.0) {
                    cout << "Honor Status: Honor Student!" << endl;
                }
                else if (lastAverage >= PASSING_MARK) {
                    cout << "Honor Status: Passed, No Honor" << endl;
                }
                else {
                    cout << "Honor Status: No Honor - Failed" << endl;
                }
            }
            break;
        }
        case 4: {
            cout << "Thank you for using the system. Goodbye!" << endl;
            break;
        }
        default: {
            cout << "Invalid choice! Please try again." << endl;
            break;
        }
        }
    } while (choice != 4);

    return 0;
}