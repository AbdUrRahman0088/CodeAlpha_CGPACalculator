#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
class Course{
    private:
        string courseName;
        string grade;
        int creditHours;
        double gradePoints;
    public:
        Course(string name, string g, int credits){
            courseName =name;
            grade = g;
            gradePoints = calculateGradePoints(g);
        }
        double calculateGradePoints(string g){
            if(g == "A" || g=="A+")
                return 4.0;
                else if(g == "A-")
                    return 3.9;
                    else if(g == "B+")
                        return 3.5;
                        else if(g == "B")
                            return 3.0;
                            else if(g == "B-")
                                return 2.7;
                                else if(g == "C+")
                                    return 2.3;
                                    else if(g == "C")
                                        return 2.0;
                                        else if(g == "C-")
                                            return 1.7;
                                            else if(g == "D+")
                                                return 1.3;
                                                else if(g == "D")
                                                    return 1.0;
                                                    else if(g == "F")
                                                        return 0.0;
                                                        else
                                                            return -1.0; // Invalid grade
        }

    double getGradePoints() const {
        return gradePoints * creditHours;
    }
    int getCreditHours() const {
        return creditHours;
    }
    void displayCourse() const{
        cout << left << setw(20) << courseName << setw(10) << grade << setw(15) << creditHours << setw(15) << gradePoints << endl;

    }
};

class CGPACalculator{
    private:
        vector<Course> courses;
        double previousCGPA;
        int previousCredits;
    public:
        CGPACalculator(){
            previousCGPA = 0.0;
            previousCredits = 0;
        }
        void setPreviousRecord(double cgpa, int credits){
            previousCGPA = cgpa;
            previousCredits = credits;
        }
        void addCourse(string name, string grade, int credits){
            courses.push_back(Course(name, grade, credits));
        }
        double calculateSemesterCGPA() const{
            double totalGradePoints = 0.0;
            int totalCredits = 0;
            for(const auto& course : courses){
                totalGradePoints += course.getGradePoints();
                totalCredits += course.getCreditHours();
            }
            if(totalCredits == 0)
                return 0;
            return totalGradePoints / totalCredits;
        }
        double calculateCGPA() const{
            double currentGradePoints = 0.0;
            int currentCredits = 0;

            for(const auto& course : courses){
                currentGradePoints += course.getGradePoints();
                currentCredits += course.getCreditHours();
            }
            double previousGradePoints = previousCGPA * previousCredits;
            int overallCredits = previousCredits + currentCredits;
            if(overallCredits == 0)
                return 0;
            return (previousGradePoints + currentGradePoints) / overallCredits;
        }
        void displayResult() const{
            cout << "\n ================== Course Details ==================" << endl;
            cout << left << setw(20) << "Course Name" << setw(10) << "Grade" << setw(15) << "Credit Hours" << setw(15) << "Grade Points" << endl;
            cout << "---------------------------------------------------" << endl;
            for(const auto& course : courses){
                course.displayCourse();
            }
            cout << "\nSemester CGPA:" << fixed << setprecision(2) << calculateSemesterCGPA() << endl;
            cout << "Overall CGPA:" << fixed << setprecision(2) << calculateCGPA() << endl;
        }
};

int main(){
    CGPACalculator student;
    int numCourses;
    cout << "================== CGPA Calculator ==================\n" << endl;
    double prevCGPA;
    int prevCredits;
    cout << "Enter Previous CGPA: ";
    cin >> prevCGPA;
    cout << "Enter Total Previous Credits Hours: ";
    cin >> prevCredits;
    student.setPreviousRecord(prevCGPA, prevCredits);
    cout << "Enter number of courses taken this semester: ";
    cin >> numCourses;
    for(int i=0; i<numCourses; i++){
        string courseName, grade;
        int creditHours;
        cout << "Enter Course Name: ";
        cin >> courseName;
        cout << "Enter Grade (A, A-, B+, etc.): ";
        cin >> grade;
        cout << "Enter Credit Hours: ";
        cin >> creditHours;
        student.addCourse(courseName, grade, creditHours);
    }
    student.displayResult();
    return 0;
}