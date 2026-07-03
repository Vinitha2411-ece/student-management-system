#include <iostream>
#include <string>
#include <fstream>
using namespace std;
class Student
{
public:
    int rollNo;
    string name;
    int age;
    string department;
    string year;
    string phone;
    
};
void saveStudents(Student s[], int count)
{
    ofstream file("students.txt");

    if (!file)
    {
        cout << "Error opening file!" << endl;
        return;
    }

    for(int i = 0; i < count; i++)
    {
        file << s[i].rollNo << endl;
        file << s[i].name << endl;
        file << s[i].age << endl;
        file << s[i].department << endl;
        file << s[i].year << endl;
        file << s[i].phone << endl;
    }

    file.close();
}
void addStudent(Student s[], int &count)
{
    if (count >= 100)
    {
        cout << "Student limit reached!\n";
        return;
    }
    cout << "\nEnter Roll Number: ";
    cin >> s[count].rollNo;
    bool exists = false;

    for(int i = 0; i < count; i++)
        {
            if(s[i].rollNo == s[count].rollNo)
                {
                    exists = true;
                    break;
                }
        }

        if(exists)
        {
            cout << "Roll Number already exists!\n";
            return;
        }
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, s[count].name);
        cout << "Enter Age: ";
        cin >> s[count].age;
        cin.ignore();
        cout << "Enter department: ";
        getline(cin, s[count].department);
        cout << "Enter year: ";
        getline(cin, s[count].year);
        cout << "Enter phone: ";
        getline(cin, s[count].phone );
        count++;
        saveStudents(s, count);
        cout << "Student Added Successfully!\n";
}
void displayStudents(Student s[], int count)
{
    if(count == 0)
    {
        cout << "\nNo student records found.\n";
    }
    else
    {
        cout << "\n----- Student Details -----\n";
        for(int i = 0; i < count; i++)
        {
                    
            cout << "\nStudent " << i + 1 << endl;
            cout << "Roll No : " << s[i].rollNo << endl;
            cout << "Name    : " << s[i].name << endl;
            cout << "Age     : " << s[i].age << endl;
            cout << "Department  : " << s[i].department << endl;
            cout << "year  : " << s[i].year<< endl;
            cout << "phone : " << s[i].phone<< endl;
            }
    }  
}
void searchStudent(Student s[], int count)
{
    int roll;
    bool found = false;
    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;
    for(int i = 0; i < count; i++)
    {
        if(s[i].rollNo == roll)
        {
            cout << "\nStudent Found\n";
            cout << "Roll No : " << s[i].rollNo << endl;
            cout << "Name    : " << s[i].name << endl;
            cout << "Age     : " << s[i].age << endl;
            cout << "Department  : " << s[i].department << endl;
            cout << "year  : " << s[i].year << endl;
            cout << "phone  : " << s[i].phone << endl;
            found = true;
            break;
        }
    }
    if(!found)
    {
        cout << "Student Not Found.\n";
    }

}
void updateStudent(Student s[], int count)
{
    int roll;
    bool found = false;
    cout << "\nEnter Roll Number to update: ";
    cin >> roll;
    for(int i = 0; i < count; i++)
    {
        if(s[i].rollNo == roll)
        {
            cout << "\nStudent Found\n";
            cout << "\nEnter the new Roll Number: ";
            cin >> s[i].rollNo;
            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, s[i].name);
            cout << "Enter the Age: ";
            cin >> s[i].age;
            cin.ignore();
            cout << "Enter department: ";
            getline(cin, s[i].department);
            cout << "Enter year: ";
            getline(cin, s[i].year);
            cout << "Enter phone: ";
            getline(cin, s[i].phone );
            saveStudents(s, count);
            cout << "Student details updated Successfully!\n";
            found = true;
            break;
        }
    }
    if(!found)
    {
        cout << "Student Not Found.\n";
    }
}
void deleteStudent(Student s[], int &count)
{
    int roll;
    bool found = false;
    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;
    for(int i = 0; i < count; i++)
    {
        if(s[i].rollNo == roll)
        {
            for(int j = i; j < count - 1; j++)
            {
                s[j] = s[j + 1];
            }
            count--;
            found = true;
            saveStudents(s, count);
            cout << "Student Record Deleted Successfully.\n";
            break;
        }
    }
    if(!found)
    {
        cout << "Student Not Found.\n";
    }
}
void loadStudents(Student s[], int &count)
{
    ifstream file("students.txt");

    if (!file)
    {
        cout << "Cannot open file!" << endl;
        return;
    }
    count = 0;

    while (true)
    {
        if (!(file >> s[count].rollNo))
            break;
        file.ignore();
        getline(file, s[count].name);
        file >> s[count].age;
        file.ignore();
        getline(file, s[count].department);
        getline(file, s[count].year);
        getline(file, s[count].phone);
        count++;
    }
    
    file.close();
}
int main()
{
    Student s[100];
    int count = 0;
    loadStudents(s, count);
    
    int choice;
    do
    {
        cout << "\n\t\tSTUDENT MANAGEMENT SYSTEM\t\t\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout <<"5. Delete Student\n ";
        cout <<"6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice)
        {
        case 1:
            {
            addStudent(s, count);
            break;
            }
        case 2:
        {
            displayStudents(s, count);
            break;
        }
        case 3:
        {
            searchStudent(s, count);
            break;
        }
        case 4:
        {
            updateStudent(s, count); 
            break;
        }
        case 5:
        {
            deleteStudent(s, count);
            break;
        }
        case 6:
            cout << "\nThank You!\n";
            break;
        default:
            cout << "\nInvalid Choice.\n";
        }
    } while(choice != 6);
    return 0;
}
