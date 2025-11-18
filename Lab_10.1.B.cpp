#include <iostream>
#include <iomanip>
#include <string>
#include <locale>

using namespace std;

// Перелік спеціальностей
enum Specialty {
    COMPUTER_SCIENCE,
    MATHEMATICS,
    PHYSICS,
    ENGINEERING
};

// Структура студента
struct Student {
    string surname;
    int course;
    Specialty specialty;
    int physicsGrade;
    int mathGrade;
    int informaticsGrade;
    int programingGrade;
    int methodGrade;
    int pedagogicGrade;
};

// Функція для отримання назви спеціальності
string getSpecialtyName(Specialty spec) {
    switch(spec) {
        case COMPUTER_SCIENCE: return "Комп'ютерні науки";
        case MATHEMATICS: return "Математика";
        case PHYSICS: return "Фізика";
        case ENGINEERING: return "Інженерія";
        default: return "Невідома";
    }
}

// Функція для введення спеціальності
Specialty inputSpecialty() {
    int choice;
    cout << "Оберіть спеціальність:\n";
    cout << "0 - Комп'ютерні науки\n";
    cout << "1 - Математика\n";
    cout << "2 - Фізика\n";
    cout << "3 - Інженерія\n";
    cout << "Ваш вибір: ";
    cin >> choice;
    
    while(choice < 0 || choice > 3) {
        cout << "Невірний вибір! Спробуйте ще раз: ";
        cin >> choice;
    }
    
    return static_cast<Specialty>(choice);
}

// Функція для введення оцінки
int inputGrade(const string& subject) {
    int grade;
    cout << "Оцінка з " << subject << " (2-5): ";
    cin >> grade;
    
    while(grade < 2 || grade > 5) {
        cout << "Невірна оцінка! Введіть число від 2 до 5: ";
        cin >> grade;
    }
    
    return grade;
}

// Функція для формування масиву студентів
Student* createStudentArray(int& count) {
    cout << "Введіть кількість студентів: ";
    cin >> count;
    
    while(count <= 0) {
        cout << "Кількість має бути додатною! Спробуйте ще раз: ";
        cin >> count;
    }
    
    Student* students = new Student[count];
    
    for(int i = 0; i < count; i++) {
        cout << "\n=== Введення даних студента №" << (i + 1) << " ===\n";
        
        cout << "Прізвище: ";
        cin.ignore();
        getline(cin, students[i].surname);
        
        cout << "Курс (1-6): ";
        cin >> students[i].course;
        while(students[i].course < 1 || students[i].course > 6) {
            cout << "Невірний курс! Введіть число від 1 до 6: ";
            cin >> students[i].course;
        }
        
        students[i].specialty = inputSpecialty();
        students[i].physicsGrade = inputGrade("фізики");
        students[i].mathGrade = inputGrade("математики");
        students[i].informaticsGrade = inputGrade("інформатики");
        students[i].programingGrade = inputGrade("програмування");
        students[i].methodGrade = inputGrade("чисельні методи");
        students[i].pedagogicGrade = inputGrade("педагогіка");
    
    }
    
    return students;
}

// Функція для виведення таблиці студентів
void displayStudentTable(const Student* students, int count) {
    cout << "\n";
    cout << string(120, '=') << endl;
    cout << "                            СПИСОК СТУДЕНТІВ" << endl;
    cout << string(120, '=') << endl;
    
    // Шапка таблиці
    cout << left;
    cout << "| " << setw(3) << "№"
         << " | " << setw(20) << "Прізвище"
         << " | " << setw(4) << "Курс"
         << " | " << setw(20) << "Спеціальність"
         << " | " << setw(9) << "Фізика"
         << " | " << setw(10) << "Математика"
         << " | " << setw(12) << "Інформатика"
         << " |" << endl;
    cout << string(120, '-') << endl;
    
    // Виведення даних студентів
    for(int i = 0; i < count; i++) {
        cout << "| " << setw(3) << (i + 1)
             << " | " << setw(20) << students[i].surname
             << " | " << setw(4) << students[i].course
             << " | " << setw(20) << getSpecialtyName(students[i].specialty)
             << " | " << setw(9) << students[i].physicsGrade
             << " | " << setw(10) << students[i].mathGrade
             << " | " << setw(12) << students[i].informaticsGrade
              << " | " << setw(9) << students[i].programingGrade
             << " | " << setw(10) << students[i].methodGrade
             << " | " << setw(12) << students[i].pedagogicGrade
             << " |" << endl;
    }
    
    cout << string(120, '=') << endl;
}

// Функція для перевірки, чи є студент відмінником
bool isExcellentStudent(const Student& student) {
    return (student.physicsGrade == 5 && 
            student.mathGrade == 5 && 
            student.informaticsGrade == 5);
}

// Функція для обчислення відсотку відмінників
double calculateExcellentPercentage(const Student* students, int count) {
    int excellentCount = 0;
    
    for(int i = 0; i < count; i++) {
        if(isExcellentStudent(students[i])) {
            excellentCount++;
        }
    }
    
    return (count > 0) ? (excellentCount * 100.0 / count) : 0.0;
}

// Функція для виведення студентів з відмінною оцінкою з фізики
void displayStudentsWithPhysics5(const Student* students, int count) {
    cout << "\nСтуденти, які отримали з фізики оцінку \"5\":\n";
    cout << string(50, '-') << endl;
    
    bool found = false;
    for(int i = 0; i < count; i++) {
        if(students[i].physicsGrade == 5) {
            cout << "- " << students[i].surname << endl;
            found = true;
        }
    }
    
    if(!found) {
        cout << "Немає студентів з оцінкою \"5\" з фізики." << endl;
    }
    
    cout << string(50, '-') << endl;
}

int main() {
    // Встановлення локалі для коректного виведення кирилиці
    setlocale(LC_ALL, "");
    
    int studentCount;
    
    // Формування масиву студентів
    Student* students = createStudentArray(studentCount);
    
    // Виведення таблиці студентів
    displayStudentTable(students, studentCount);
    
    // Завдання 1: Обчислення відсотку відмінників
    double excellentPercent = calculateExcellentPercentage(students, studentCount);
    cout << "\nВідсоток студентів-відмінників: " << fixed << setprecision(2) 
         << excellentPercent << "%" << endl;
    
    // Завдання 2: Виведення студентів з оцінкою 5 з фізики
    displayStudentsWithPhysics5(students, studentCount);
    
    // Звільнення пам'яті
    delete[] students;
    
    return 0;
}