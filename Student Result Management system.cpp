#include<iostream>
#include<string>
#include<fstream>  
using namespace std;

struct Student
{
    int roll_no;
    string name;
    float marks[5];

    void input_detail()
    {
        cout << "Enter roll number: ";
        cin >> roll_no;
        cin.ignore();
        cout << "Enter name: ";
        getline(cin, name);

        for (int i = 0; i < 5; i++)
        {
            while (true)
            {
                cout << "Enter marks of subject " << i + 1 << ": ";
                cin >> marks[i];
                if (marks[i] >= 0 && marks[i] <= 100)
                    break;
                else
                    cout << "? Invalid, please enter between 0–100.\n";
            }
        }
    }

    void save_to_file()
    {
        ofstream fout("students.txt", ios::app);
        fout << roll_no << endl;
        fout << name << endl;
        for (int i = 0; i < 5; i++)
            fout << marks[i] << " ";
        fout << endl;
        fout.close();
    }

    void cal_marks()
    {
        int total_marks = 0;
        for (int i = 0; i < 5; i++)
            total_marks += marks[i];

        float avg = (float)total_marks / 5;
        cout << "Roll No: " << roll_no << " | Name: " << name << endl;
        cout << "Total Marks: " << total_marks << endl;
        cout << "Average: " << avg << endl;

        if (avg >= 90)
            cout << "Grade: A\n";
        else if (avg >= 80) cout << "Grade: B\n";
        else if (avg >= 70) cout << "Grade: C\n";
        else if (avg >= 60) cout << "Grade: D\n";
        else cout << "Grade: Fail";
    }
};

int main()
{
    int choice;

    do
    {
        cout << "\n========= MENU =========" << endl;
        cout << "1. Add New Student" << endl;
        cout << "2. View All Students" << endl;
        cout << "3. Search by Roll Number" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: " << endl;
        cin >> choice;

        if (choice == 1)
        {
            Student s;
            s.input_detail();
            s.save_to_file();
            cout << " Student added & saved successfully!";
        }
        else if (choice == 2)
        {
            ifstream fin("students.txt");
            if (!fin)
            {
                cout << "No student records found!";
            }
            else
            {
                cout << "Students Report";
                while (!fin.eof())
                {
                    Student s;
                    fin >> s.roll_no;
                    fin.ignore();
                    getline(fin, s.name);

                    for (int i = 0; i < 5; i++)
                        fin >> s.marks[i];

                    if (!fin.fail())
                        s.cal_marks();

                    string dummy;
                    getline(fin, dummy);
                }
                fin.close();
            }
        }
        else if (choice == 3)
        {
            int roll;
            cout << "Enter roll number to search: ";
            cin >> roll;
            ifstream fin("students.txt");
            bool found = false;

            while (!fin.eof())
            {
                Student s;
                fin >> s.roll_no;
                fin.ignore();
                getline(fin, s.name);

                for (int i = 0; i < 5; i++)
                    fin >> s.marks[i];

                if (!fin.fail() && s.roll_no == roll)
                {
                    s.cal_marks();
                    found = true;
                    break;
                }
                string dummy;
                getline(fin, dummy);
            }
            fin.close();

            if (!found)
                cout << " Student with Roll No " << roll << " not found!";
        }
        else if (choice == 4)
        {
            cout << "Exiting program..";
        }
        else
        {
            cout << "Invalid choice, please try again!";
        }

    } while (choice != 4);

    return 0;
}