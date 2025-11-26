#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

struct Student {
    string surname;
    int physics;
    int math;
    int cs;
};

void ClearInputBuffer() {
    while (cin.get() != '\n');
}

int InputInt(const string& prompt, int minValue = -1000000, int maxValue = 1000000) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue) {
            ClearInputBuffer();
            return value;
        }
        else {
            cout << "Invalid input. Please try again.\n";
            cin.clear();
            ClearInputBuffer();
        }
    }
}

string InputString(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

double AverageGrade(const Student& s) {
    return (s.physics + s.math + s.cs) / 3.0;
}


void AddStudent(Student*& arr, int& size) {
    Student newStudent;
    newStudent.surname = InputString("Enter student surname: ");
    newStudent.physics = InputInt("Physics grade (0-100): ", 0, 100);
    newStudent.math = InputInt("Math grade (0-100): ", 0, 100);
    newStudent.cs = InputInt("Computer Science grade (0-100): ", 0, 100);

    Student* temp = new Student[size + 1];
    for (int i = 0; i < size; ++i)
        temp[i] = arr[i];
    temp[size] = newStudent;
    delete[] arr;
    arr = temp;
    ++size;

    cout << "Student added.\n";
}

void RemoveStudent(Student*& arr, int& size) {
    string surname = InputString("Enter surname of student to remove: ");
    int index = -1;
    for (int i = 0; i < size; ++i) {
        if (arr[i].surname == surname) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    Student* temp = new Student[size - 1];
    for (int i = 0, j = 0; i < size; ++i) {
        if (i != index)
            temp[j++] = arr[i];
    }
    delete[] arr;
    arr = temp;
    --size;
    cout << "Student removed.\n";
}

void EditStudent(Student* arr, int size) {
    string surname = InputString("Enter surname of student to edit: ");
    for (int i = 0; i < size; ++i) {
        if (arr[i].surname == surname) {
            cout << "Editing student " << arr[i].surname << ":\n";
            arr[i].physics = InputInt("New physics grade: ", 0, 100);
            arr[i].math = InputInt("New math grade: ", 0, 100);
            arr[i].cs = InputInt("New computer science grade: ", 0, 100);
            cout << "Data updated.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void SortBySurname(Student* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (arr[j].surname > arr[j + 1].surname) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    cout << "Sorted by surname.\n";
}

void SortByAverage(Student* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (AverageGrade(arr[j]) < AverageGrade(arr[j + 1])) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    cout << "Sorted by average grade.\n";
}

void SortBySubject(Student* arr, int size, int subject) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            int grade_j = (subject == 1 ? arr[j].physics : (subject == 2 ? arr[j].math : arr[j].cs));
            int grade_j1 = (subject == 1 ? arr[j + 1].physics : (subject == 2 ? arr[j + 1].math : arr[j + 1].cs));
            if (grade_j < grade_j1) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    cout << "Sorted by subject grade.\n";
}

void PrintStudents(const Student* arr, int size) {
    cout << left << setw(20) << "Surname" << setw(10) << "Physics"
        << setw(10) << "Math" << setw(15) << "Computer Sci" << setw(10) << "Average" << "\n";
    cout << string(65, '-') << "\n";
    for (int i = 0; i < size; ++i) {
        cout << left << setw(20) << arr[i].surname
            << setw(10) << arr[i].physics
            << setw(10) << arr[i].math
            << setw(15) << arr[i].cs
            << setw(10) << fixed << setprecision(2) << AverageGrade(arr[i]) << "\n";
    }
}


bool LoadFromFile(Student*& arr, int& size) {
    string filename = InputString("Enter filename to load: ");
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Failed to open file.\n";
        return false;
    }

    int n;
    fin >> n;
    ClearInputBuffer();

    delete[] arr;
    arr = new Student[n];
    size = n;
    for (int i = 0; i < n; ++i) {
        getline(fin, arr[i].surname);
        fin >> arr[i].physics >> arr[i].math >> arr[i].cs;
        ClearInputBuffer();
    }
    fin.close();
    cout << "Data loaded from file.\n";
    return true;
}

void SaveToFile(const Student* arr, int size) {
    string filename = InputString("Enter filename to save: ");
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Failed to open file.\n";
        return;
    }
    fout << size << "\n";
    for (int i = 0; i < size; ++i) {
        fout << arr[i].surname << "\n"
            << arr[i].physics << " " << arr[i].math << " " << arr[i].cs << "\n";
    }
    fout.close();
    cout << "Data saved to file.\n";
}

void Menu(Student*& arr, int& size) {
    int choice;
    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Add student\n";
        cout << "2. Remove student\n";
        cout << "3. Edit student\n";
        cout << "4. Print students\n";
        cout << "5. Sort by surname\n";
        cout << "6. Sort by average grade\n";
        cout << "7. Sort by subject\n";
        cout << "8. Load from file\n";
        cout << "9. Save to file\n";
        cout << "0. Exit\n";
        choice = InputInt("Choose an option: ", 0, 9);

        switch (choice) {
        case 1: AddStudent(arr, size); break;
        case 2: RemoveStudent(arr, size); break;
        case 3: EditStudent(arr, size); break;
        case 4: PrintStudents(arr, size); break;
        case 5: SortBySurname(arr, size); break;
        case 6: SortByAverage(arr, size); break;
        case 7: {
            int subj = InputInt("Choose subject (1-Physics, 2-Math, 3-Computer Sci): ", 1, 3);
            SortBySubject(arr, size, subj);
            break;
        }
        case 8: LoadFromFile(arr, size); break;
        case 9: SaveToFile(arr, size); break;
        }
    } while (choice != 0);
}

int main() {
    Student* students = nullptr;
    int size = 0;

    Menu(students, size);

    delete[] students;
    return 0;
}
