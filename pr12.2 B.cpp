#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>
#include <cmath> 
using namespace std;

enum Specializacia { KN, INF, ME, FINF, TN };
enum Kurs { I = 1, II, III, IV, V, VI };

struct Student
{
    char prizv[100];
    Kurs kurs;
    Specializacia specializacia;
    unsigned physics;
    unsigned math;
    union
    {
        int program;
        int chusmet;
        int pedagogika;
    };
};

void Create(const char* fName);
void Print(const char* fName);
void PrintAverage(const char* fName);
double GetAverageGrade(Student s);

void PrintBestStudent(const char* fName);    
void PrintPercentExcellent(const char* fName); 

int main()
{
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fName[100];
    cout << "Введіть ім'я файлу: ";
    cin >> fName;

    int menuItem;
    do {
        cout << endl;
        cout << "Виберіть дію:" << endl;
        cout << " [1] - Введення даних у файл" << endl;
        cout << " [2] - Вивід даних на екран (Таблиця)" << endl;
        cout << " [3] - Вивід середніх балів" << endl;
        cout << " [4] - Студент з найвищим середнім балом (Варіант 19)" << endl;
        cout << " [5] - Відсоток відмінників (Варіант 19)" << endl;
        cout << " [0] - Вихід" << endl;
        cout << "Введіть значення: "; cin >> menuItem;
        cout << endl;

        switch (menuItem)
        {
        case 1:
            Create(fName);
            break;
        case 2:
            Print(fName);
            break;
        case 3:
            PrintAverage(fName);
            break;
        case 4:
            PrintBestStudent(fName);
            break;
        case 5:
            PrintPercentExcellent(fName);
            break;
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення!" << endl;
        }
    } while (menuItem != 0);

    return 0;
}

void Create(const char* fName)
{
    ofstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу для запису!" << endl;
        return;
    }

    int N;
    cout << "Введіть кількість студентів N: "; cin >> N;

    Student s;
    int specializacia;
    int kurs;

    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;

        cin.ignore();
        cout << " прізвище: ";
        cin.getline(s.prizv, 99);

        cout << " курс: ";
        cin >> kurs;
        s.kurs = (Kurs)kurs;

        cout << " спеціалізація (0 - КН, 1 - Інф, 2 - Мат.Ек, 3 - Фіз.Інф, 4 - Труд.Нав): ";
        cin >> specializacia;
        s.specializacia = (Specializacia)specializacia;

        cout << " оцінка з фізики: "; cin >> s.physics;
        cout << " оцінка з математики: "; cin >> s.math;

        s.program = 0; 

        switch (s.specializacia)
        {
        case KN:
            cout << " оцінка з програмування: "; cin >> s.program;
            break;
        case INF:
            cout << " оцінка з чисельних методів: "; cin >> s.chusmet;
            break;
        case ME:
        case FINF:
        case TN:
            cout << " оцінка з педагогіки: "; cin >> s.pedagogika;
            break;
        }

        f.write((char*)&s, sizeof(Student));
        cout << endl;
    }
    f.close();
}

void Print(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу для читання" << endl;
        return;
    }

    string strSpecializacia[] = { "КН", "Інформ.", "Мат.Ек.", "Фіз.Інф.", "Труд.Нав." };

    cout << "==========================================================================================" << endl;
    cout << "| № |    Прізвище    | Курс | Спеціальн. | Фіз | Мат | Прог | ЧисМ | Педаг |" << endl;
    cout << "------------------------------------------------------------------------------------------" << endl;

    Student s;
    int i = 0;

    while (f.read((char*)&s, sizeof(Student)))
    {
        cout << "| " << setw(1) << right << i + 1 << " ";
        cout << "| " << setw(14) << left << s.prizv;
        cout << "| " << setw(4) << right << s.kurs << " ";
        cout << "| " << setw(10) << left << strSpecializacia[s.specializacia] << " ";
        cout << "| " << setw(3) << right << s.physics << " ";
        cout << "| " << setw(3) << right << s.math << " ";

        switch (s.specializacia)
        {
        case KN:
            cout << "| " << setw(4) << right << s.program << " ";
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(7) << " ";
            break;

        case INF:
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(5) << right << s.chusmet << " ";
            cout << "|" << setw(7) << " ";
            break;

        case ME:
        case FINF:
        case TN:
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(6) << " ";
            cout << "|" << setw(6) << right << s.pedagogika << " ";
            break;
        }

        cout << "|" << endl;
        i++;
    }
    cout << "==========================================================================================" << endl;
    f.close();
}

double GetAverageGrade(Student s)
{
    double thirdSubject = 0;
    switch (s.specializacia)
    {
    case KN:
        thirdSubject = s.program;
        break;
    case INF:
        thirdSubject = s.chusmet;
        break;
    case ME:
    case FINF:
    case TN:
        thirdSubject = s.pedagogika;
        break;
    }
    return (s.physics + s.math + thirdSubject) / 3.0;
}

void PrintAverage(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу" << endl;
        return;
    }

    cout << "=======================================" << endl;
    cout << "|       СЕРЕДНІ БАЛИ СТУДЕНТІВ        |" << endl;
    cout << "---------------------------------------" << endl;

    Student s;
    while (f.read((char*)&s, sizeof(Student)))
    {
        double avg = GetAverageGrade(s);
        cout << "| " << setw(15) << left << s.prizv
            << " | " << fixed << setprecision(2) << avg << "              |" << endl;
    }
    cout << "=======================================" << endl << endl;
    f.close();
}

void PrintBestStudent(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу" << endl;
        return;
    }

    Student s;
    double maxAvg = -1.0;

    while (f.read((char*)&s, sizeof(Student)))
    {
        double avg = GetAverageGrade(s);
        if (avg > maxAvg) {
            maxAvg = avg;
        }
    }
    f.close();

    if (maxAvg < 0) {
        cout << "Файл порожній." << endl;
        return;
    }

    f.open(fName, ios::binary);
    cout << "Студент(и) з найвищим середнім балом (" << fixed << setprecision(2) << maxAvg << "):" << endl;
    cout << "---------------------------------------" << endl;

    while (f.read((char*)&s, sizeof(Student)))
    {
        double avg = GetAverageGrade(s);
        if (abs(avg - maxAvg) < 0.001) {
            cout << "- " << s.prizv << endl;
        }
    }
    cout << "---------------------------------------" << endl;
    f.close();
}

void PrintPercentExcellent(const char* fName)
{
    ifstream f(fName, ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу" << endl;
        return;
    }

    int totalStudents = 0;
    int excellentStudents = 0;
    Student s;

    while (f.read((char*)&s, sizeof(Student)))
    {
        totalStudents++;

        int thirdSubjectGrade = 0;
        switch (s.specializacia)
        {
        case KN:
            thirdSubjectGrade = s.program;
            break;
        case INF:
            thirdSubjectGrade = s.chusmet;
            break;
        default:
            thirdSubjectGrade = s.pedagogika;
            break;
        }

        if (s.physics == 5 && s.math == 5 && thirdSubjectGrade == 5) {
            excellentStudents++;
        }
    }
    f.close();

    if (totalStudents == 0) {
        cout << "Файл порожній." << endl;
    }
    else {
        double percent = ((double)excellentStudents / totalStudents) * 100.0;
        cout << "Всього студентів: " << totalStudents << endl;
        cout << "Кількість відмінників: " << excellentStudents << endl;
        cout << "Відсоток відмінників: " << fixed << setprecision(2) << percent << "%" << endl;
    }
}