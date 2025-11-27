#include <iostream>
#include <fstream>
#include <string>
#include<windows.h>
using namespace std;

// --- Структура для студента ---
struct Student {
    string surname;
    string initials;
    int grades[5];
};

// --- Функція для введення даних одного студента ---
Student inputStudent() {
    Student s;
    cout << "Прізвище: ";
    cin >> s.surname;
    cout << "Ініціали: ";
    cin >> s.initials;
    cout << "Оцінки з 5 предметів (через пробіл): ";
    for (int i = 0; i < 5; i++) {
        while (true) {
            cin >> s.grades[i];
            if (s.grades[i] >= 2 && s.grades[i] <= 5) break;
            else cout << "Помилка! Введіть оцінку від 2 до 5: ";
        }
    }
    return s;
}

// --- Функція для виводу інформації про студента ---
void printStudent(const Student& s) {
    cout << s.surname << " " << s.initials << " ";
    for (int i = 0; i < 5; i++) cout << s.grades[i] << " ";
    cout << endl;
}

// --- Функція для виводу всього списку студентів ---
void printAllStudents(Student* arr, int n) {
    if (n == 0) {
        cout << "Список порожній.\n";
        return;
    }
    for (int i = 0; i < n; i++) printStudent(arr[i]);
}

// --- Функція для додавання студента ---
Student* addStudent(Student* arr, int& n) {
    Student* newArr = new Student[n + 1];
    for (int i = 0; i < n; i++) newArr[i] = arr[i];
    newArr[n] = inputStudent();
    n++;
    delete[] arr;
    return newArr;
}

// --- Функція для редагування студента ---
void editStudent(Student* arr, int n) {
    if (n == 0) {
        cout << "Список порожній.\n";
        return;
    }
    cout << "Введіть номер студента для редагування (1-" << n << "): ";
    int index;
    cin >> index;
    if (index < 1 || index > n) {
        cout << "Некоректний номер!\n";
        return;
    }
    arr[index - 1] = inputStudent();
}

// --- Функція для видалення студента ---
Student* deleteStudent(Student* arr, int& n) {
    if (n == 0) {
        cout << "Список порожній.\n";
        return arr;
    }
    cout << "Введіть номер студента для видалення (1-" << n << "): ";
    int index;
    cin >> index;
    if (index < 1 || index > n) {
        cout << "Некоректний номер!\n";
        return arr;
    }
    Student* newArr = new Student[n - 1];
    for (int i = 0, j = 0; i < n; i++) {
        if (i != index - 1) newArr[j++] = arr[i];
    }
    n--;
    delete[] arr;
    return newArr;
}

// --- Функції для фільтрації студентів ---
void printAllFives(Student* arr, int n) {
    for (int i = 0; i < n; i++) {
        bool allFives = true;
        for (int j = 0; j < 5; j++) {
            if (arr[i].grades[j] != 5) allFives = false;
        }
        if (allFives) printStudent(arr[i]);
    }
}

void printWithThrees(Student* arr, int n) {
    for (int i = 0; i < n; i++) {
        bool hasThree = false;
        for (int j = 0; j < 5; j++) {
            if (arr[i].grades[j] == 3) hasThree = true;
        }
        if (hasThree) printStudent(arr[i]);
    }
}

void printWithSingleTwo(Student* arr, int n) {
    for (int i = 0; i < n; i++) {
        int countTwo = 0;
        for (int j = 0; j < 5; j++) {
            if (arr[i].grades[j] == 2) countTwo++;
        }
        if (countTwo == 1) printStudent(arr[i]);
    }
}

// --- Функції для роботи з файлами ---
Student* readFromFile(int& n) {
    string filename;
    cout << "Введіть ім'я файлу для читання: ";
    cin >> filename;
    ifstream fin(filename);
    if (!fin) {
        cout << "Не вдалося відкрити файл.\n";
        n = 0;
        return nullptr;
    }
    fin >> n;
    Student* arr = new Student[n];
    for (int i = 0; i < n; i++) {
        fin >> arr[i].surname >> arr[i].initials;
        for (int j = 0; j < 5; j++) fin >> arr[i].grades[j];
    }
    fin.close();
    return arr;
}

void writeToFile(Student* arr, int n) {
    string filename;
    cout << "Введіть ім'я файлу для запису: ";
    cin >> filename;
    ofstream fout(filename);
    if (!fout) {
        cout << "Не вдалося відкрити файл для запису.\n";
        return;
    }
    fout << n << endl;
    for (int i = 0; i < n; i++) {
        fout << arr[i].surname << " " << arr[i].initials << " ";
        for (int j = 0; j < 5; j++) fout << arr[i].grades[j] << " ";
        fout << endl;
    }
    fout.close();
    cout << "Дані записано успішно.\n";
}

// --- Меню ---
void menu() {
    Student* arr = nullptr;
    int n = 0;
    int choice;
    do {
        cout << "\nМеню:\n";
        cout << "1. Додати студента\n";
        cout << "2. Видалити студента\n";
        cout << "3. Редагувати студента\n";
        cout << "4. Вивести всіх студентів\n";
        cout << "5. Вивести студентів, що склали на 5\n";
        cout << "6. Вивести студентів з трійками\n";
        cout << "7. Вивести студентів з одною двійкою\n";
        cout << "8. Зчитати дані з файлу\n";
        cout << "9. Записати дані у файл\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: arr = addStudent(arr, n); break;
        case 2: arr = deleteStudent(arr, n); break;
        case 3: editStudent(arr, n); break;
        case 4: printAllStudents(arr, n); break;
        case 5: printAllFives(arr, n); break;
        case 6: printWithThrees(arr, n); break;
        case 7: printWithSingleTwo(arr, n); break;
        case 8:
            delete[] arr;
            arr = readFromFile(n);
            break;
        case 9: writeToFile(arr, n); break;
        case 0: break;
        default: cout << "Невірний вибір!\n"; break;
        }
    } while (choice != 0);

    delete[] arr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    menu();
    return 0;
}

