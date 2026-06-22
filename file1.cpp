#include <iostream>
#include <fstream>
using namespace std;

struct Student
{
    int rollNo;
    char name[50];
    int age;
    float marks;
};

Student s;

void addStudent()
{
    ofstream file("students.dat", ios::app);
    //ofstream stands for Output File Stream.It is used to write data into a file.
    //"students.dat" This is the name of the file.
    //ios::app means append mode.

    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;

    cout << "Enter Name: ";
    cin >> s.name;

    cout << "Enter Age: ";
    cin >> s.age;

    cout << "Enter Marks: ";
    cin >> s.marks;

    file.write((char*)&s, sizeof(s));
    //Start at the memory address of s and write exactly sizeof(s) bytes into the file
    //But &s is of type Student* So we convert (cast) it to a char*. (char*)&s

    file.close();

    cout << "\nStudent Added Successfully!\n";
}



void displayStudents()
{
    ifstream file("students.dat");
    //creates a file object named file that can read data from a file.

    cout << "\n------ Student Records ------\n";

    while(file.read((char*)&s, sizeof(s)))
    {
        cout << "\nRoll No : " << s.rollNo;
        cout << "\nName    : " << s.name;
        cout << "\nAge     : " << s.age;
        cout << "\nMarks   : " << s.marks;
        cout << "\n---------------------------";
    }

    file.close();
}


void searchStudent()
{
    int roll;
    bool found = false;

    cout << "Enter Roll Number: ";
    cin >> roll;

    ifstream file("students.dat");

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.rollNo == roll)
        {
            cout << "\nStudent Found\n";
            cout << "Roll No : " << s.rollNo << endl;
            cout << "Name    : " << s.name << endl;
            cout << "Age     : " << s.age << endl;
            cout << "Marks   : " << s.marks << endl;
            found = true;
        }
    }

    file.close();

    if(!found)
        cout << "\nStudent Not Found!\n";
}


void updateStudent()
{
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    fstream file("students.dat", ios::in | ios::out);
    //fstream can do both reading and writing.
    //The | combines multiple file modes.

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.rollNo == roll)
        {
            cout << "Enter New Name: ";
            cin >> s.name;

            cout << "Enter New Age: ";
            cin >> s.age;

            cout << "Enter New Marks: ";
            cin >> s.marks;

            int pos = file.tellg();
            //It returns the current position of the read pointer (get pointer) in the file.

            file.seekp(pos - sizeof(s));
            //It moves the write pointer (put pointer) to a specific position in the file.

            file.write((char*)&s, sizeof(s));

            found = true;

            cout << "\nRecord Updated Successfully!\n";

            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nStudent Not Found!\n";
}



void deleteStudent()
{
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.dat");
    ofstream temp("temp.dat");

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.rollNo != roll)
        {
            temp.write((char*)&s, sizeof(s));
        }
        else
        {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if(found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}



int main()
{
    int choice;

    do
    {
        cout << "\n============================";
        cout << "\n STUDENT MANAGEMENT SYSTEM";
        cout << "\n============================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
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
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}