#include <iostream>
#include<vector>
#include<fstream>
#include <iomanip>
using namespace std;
////////student class/////////
class Student
{
public:
    string name;
    int rollNo;
    string branch;
    float cgpa;
};
/////////menu function////////
void menu()
{
    cout << "========================================\n";
    cout << "     STUDENT MANAGEMENT SYSTEM\n";
    cout << "========================================\n\n";

    cout << "1. Add Student\n";
    cout << "2. Display Students\n";
    cout << "3. Search Student\n";
    cout << "4. Update Student\n";
    cout << "5. Delete Student\n";
    cout << "6. Exit\n\n";

    cout << "Enter your choice: ";
    
}

/////////student vector//////////
vector<Student> students;
/////////file saving function//////////
void saveToFile()
{
    ofstream file("students.txt");

    for(int i = 0; i < students.size(); i++)
    {
        file << students[i].name << endl;
        file << students[i].rollNo << endl;
        file << students[i].branch << endl;
        file << students[i].cgpa << endl;
    }

    file.close();
}
/////////file loading function////////
void loadFromFile()
{
    ifstream file("students.txt");

    if(!file)
        return;

    Student s;

    while(getline(file, s.name))
    {
        file >> s.rollNo;
        file.ignore();

        getline(file, s.branch);

        file >> s.cgpa;
        file.ignore();

        students.push_back(s);
    }

    file.close();
}
//////////adding student/////////
void addStudent()
{
    Student s;

    cout << "\nEnter Name: ";
    cin.ignore();
    getline(cin, s.name);

    cout << "Enter Roll Number: ";
    cin >> s.rollNo;

    cout << "Enter Branch: ";
    cin >> s.branch;

    cout << "Enter CGPA: ";
    cin >> s.cgpa;

    students.push_back(s);
    saveToFile();

    cout << "\nStudent Added Successfully!\n";
}
/////////display function////////
void displayStudents()
{
    if(students.empty())
    {
        cout << "\nNo Student Records Found!\n";
        return;
    }

    cout << "\n========== Student Records ==========\n";

cout << left
     << setw(20) << "Name"
     << setw(12) << "Roll No"
     << setw(15) << "Branch"
     << setw(8) << "CGPA" << endl;

    for(int i = 0; i < students.size(); i++)
    {
        cout << "\nStudent " << i + 1 << endl;
        cout << "Name   : " << students[i].name << endl;
        cout << "Roll No: " << students[i].rollNo << endl;
        cout << "Branch : " << students[i].branch << endl;
        cout << "CGPA   : " << students[i].cgpa << endl;
    }
}
////////////search Function////////
void searchStudent()
{
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    for(int i = 0; i < students.size(); i++)
    {
        if(students[i].rollNo == roll)
        {
            cout << "\nStudent Found!\n\n";

            cout << "Name   : " << students[i].name << endl;
            cout << "RollNo : " << students[i].rollNo << endl;
            cout << "Branch : " << students[i].branch << endl;
            cout << "CGPA   : " << students[i].cgpa << endl;

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }
}
//////////update function/////////
void updateStudent()
{
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    for(int i = 0; i < students.size(); i++)
    {
        if(students[i].rollNo == roll)
        {
            cin.ignore();

            cout << "Enter New Name: ";
            getline(cin, students[i].name);

            cout << "Enter New Branch: ";
            cin >> students[i].branch;

            cout << "Enter New CGPA: ";
            cin >> students[i].cgpa;
             saveToFile();

            cout << "\nStudent Updated Successfully!\n";

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }
}
//////////delete function//////////
void deleteStudent()
{
    int roll;
    bool found = false;

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    for(int i = 0; i < students.size(); i++)
    {
        if(students[i].rollNo == roll)
        {
            students.erase(students.begin() + i);
             saveToFile();

            cout << "\nStudent Deleted Successfully!\n";

            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }
}

int main()
{
	loadFromFile();
    int choice;

    while(true)
    {
        menu();
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;
            case 2:
  			  displayStudents();
  				  break;
  			case 3:
    			searchStudent();
    			break;
    	    case 4:
    			updateStudent();
   			 break;	
   			case 5:
    			deleteStudent();
    		  break;

            case 6:
                cout << "\nThank you for using Student Management System!";
                return 0;

            default:
                cout << "\nInvalid Choice!\n";
        }

        cout << "\n";
    }

	
	return 0;
}
