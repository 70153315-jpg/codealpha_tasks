#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Course
{
    string grade;
    int credits;
    double points;
};

double getGradePoint(string g)
{
    if (g == "A") return 4.00;
    if (g == "A-") return 3.67;
    if (g == "B+") return 3.33;
    if (g == "B") return 3.00;
    if (g == "B-") return 2.67;
    if (g == "C+") return 2.33;
    if (g == "C") return 2.00;
    if (g == "C-") return 1.67;
    if (g == "D+") return 1.33;
    if (g == "D") return 1.00;
    return 0.00; // F or anything else
}

int main()
{
    cout << fixed << setprecision(2);

    cout << "===== GPA Calculator =====\n";
    cout << "Grading Scale: A=4.0, A-=3.67, B+=3.33, B=3.0, B-=2.67,\n";
    cout << "               C+=2.33, C=2.0, C-=1.67, D+=1.33, D=1.0, F=0.0\n\n";

    int n;
    cout << "How many courses did you take this semester? ";
    cin >> n;

    Course list[100];
    double creditSum = 0, pointSum = 0;

    for (int i = 0; i < n; i++)
    {
        cout << "\n-- Course " << (i + 1) << " --\n";
        cout << "Grade obtained: ";
        cin >> list[i].grade;
        cout << "Credit hours: ";
        cin >> list[i].credits;

        list[i].points = getGradePoint(list[i].grade);

        creditSum += list[i].credits;
        pointSum += list[i].points * list[i].credits;
    }

    double semesterGPA = (creditSum > 0) ? pointSum / creditSum : 0.0;

    double oldCGPA, oldCredits;
    cout << "\nPrevious CGPA (0 if this is your first semester): ";
    cin >> oldCGPA;
    cout << "Credit hours completed before this semester: ";
    cin >> oldCredits;

    double finalCGPA;
    if (oldCredits == 0)
        finalCGPA = semesterGPA;
    else
        finalCGPA = ((oldCGPA * oldCredits) + pointSum) / (oldCredits + creditSum);

    cout << "\n===== Summary =====\n";
    for (int i = 0; i < n; i++)
    {
        cout << "Course " << (i + 1) << ": " << list[i].grade
             << " | Credits: " << list[i].credits
             << " | Points: " << list[i].points << endl;
    }

    cout << "\nTotal Credit Hours : " << creditSum << endl;
    cout << "Total Grade Points : " << pointSum << endl;
    cout << "This Semester GPA  : " << semesterGPA << endl;
    cout << "Overall CGPA       : " << finalCGPA << endl;

    return 0;
}