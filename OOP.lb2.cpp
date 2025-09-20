#define NOMINMAX
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <fstream>
#include <cstring> // для std::memcpy
#include <limits>
#include <cstdint> // для uint32_t
#include <windows.h>

// Структура дати
struct Date
{
    int day;
    int month;
    int year;

    // Порівняння дат: старший студент перший (раніша дата -> старший)
    bool operator<(const Date& other) const
    {
        if (year != other.year)
            return year < other.year;
        if (month != other.month)
            return month < other.month;
        return day < other.day;
    }
};

//Структура студента
struct Student
{
    std::string surname;
    std::string name;    
    Date birthdate;      
};

// Допоміжні функції для бінарного файлу

// Запис рядка у файл: спочатку довжина, потім байти
void writeStringBinary(std::ofstream& ofs, const std::string& s)
{
    uint32_t len = static_cast<uint32_t>(s.size());
    ofs.write(reinterpret_cast<const char*>(&len), sizeof(len));
    if (len > 0)
        ofs.write(s.data(), len);
}

// Читання рядка з файлу
std::string readStringBinary(std::ifstream& ifs)
{
    uint32_t len = 0;
    ifs.read(reinterpret_cast<char*>(&len), sizeof(len));
    if (!ifs)
        return {};
    std::string s;
    if (len > 0)
    {
        s.resize(len);
        ifs.read(&s[0], len);
        if (!ifs)
            return {};
    }
    return s;
}

// 1.1 Функція RW() для запису у типізований файл INFO.DAT
void writeBinaryRW(const std::string& filename, const std::vector<Student>& students)
{
    std::ofstream ofs(filename, std::ios::binary);
    if (!ofs)
    {
        std::cerr << "Не вдалося відкрити файл для запису: " << filename << "\n";
        return;
    }

    uint32_t count = static_cast<uint32_t>(students.size());
    ofs.write(reinterpret_cast<const char*>(&count), sizeof(count));

    for (const auto& s : students)
    {
        writeStringBinary(ofs, s.surname);
        writeStringBinary(ofs, s.name);
        ofs.write(reinterpret_cast<const char*>(&s.birthdate.day), sizeof(s.birthdate.day));
        ofs.write(reinterpret_cast<const char*>(&s.birthdate.month), sizeof(s.birthdate.month));
        ofs.write(reinterpret_cast<const char*>(&s.birthdate.year), sizeof(s.birthdate.year));
    }

    std::cout << "Бінарний файл '" << filename << "' успішно записано (" << count << " записів).\n";
}

// 1.2 Функція RD() для читання з INFO.DAT
void readBinaryRD(const std::string& filename)
{
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs)
    {
        std::cerr << "Не вдалося відкрити файл для читання: " << filename << "\n";
        return;
    }

    uint32_t count = 0;
    ifs.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!ifs)
    {
        std::cerr << "Помилка читання кількості записів.\n";
        return;
    }

    std::cout << "Вміст бінарного файлу '" << filename << "' (" << count << "):\n";
    for (uint32_t i = 0; i < count; ++i)
    {
        Student s;
        s.surname = readStringBinary(ifs);
        s.name = readStringBinary(ifs);
        ifs.read(reinterpret_cast<char*>(&s.birthdate.day), sizeof(s.birthdate.day));
        ifs.read(reinterpret_cast<char*>(&s.birthdate.month), sizeof(s.birthdate.month));
        ifs.read(reinterpret_cast<char*>(&s.birthdate.year), sizeof(s.birthdate.year));
        if (!ifs)
        {
            std::cerr << "Помилка при читанні запису #" << i << "\n";
            return;
        }
        std::cout << s.surname << " " << s.name << " - "
            << (s.birthdate.day < 10 ? "0" : "") << s.birthdate.day << "/"
            << (s.birthdate.month < 10 ? "0" : "") << s.birthdate.month << "/"
            << s.birthdate.year << "\n";
    }
}

// 1.3 Функція RW() для запису у текстовий файл INFO.TXT
void writeTextRW(const std::string& filename, const std::vector<Student>& students)
{
    std::ofstream ofs(filename);
    if (!ofs)
    {
        std::cerr << "Не вдалося відкрити текстовий файл для запису: " << filename << "\n";
        return;
    }

    for (const auto& s : students)
    {
        ofs << s.surname << " " << s.name << " "
            << (s.birthdate.day < 10 ? "0" : "") << s.birthdate.day << "/"
            << (s.birthdate.month < 10 ? "0" : "") << s.birthdate.month << "/"
            << s.birthdate.year << "\n";
    }

    std::cout << "Текстовий файл '" << filename << "' успішно записано (" << students.size() << " записів).\n";
}

// 1.4 Функція RD() для читання з INFO.TXT
void readTextRD(const std::string& filename)
{
    std::ifstream ifs(filename);
    if (!ifs)
    {
        std::cerr << "Не вдалося відкрити текстовий файл для читання: " << filename << "\n";
        return;
    }

    std::cout << "Вміст текстового файлу '" << filename << "':\n";
    std::string line;
    while (std::getline(ifs, line))
    {
        std::cout << line << "\n";
    }
}

// Допоміжна функція для виводу студентів
void printStudents(const std::vector<Student>& students)
{
    for (const auto& s : students)
    {
        std::cout << s.surname << " " << s.name << " - "
            << (s.birthdate.day < 10 ? "0" : "") << s.birthdate.day << "/"
            << (s.birthdate.month < 10 ? "0" : "") << s.birthdate.month << "/"
            << s.birthdate.year << "\n";
    }
}

// Головна програма
int main()
{
    setlocale(LC_ALL, "Ukrainian");
    std::vector<Student> students = {
        {"Ivanenko", "Oleg", {15, 3, 2002}},
        {"Petrenko", "Anna", {20, 7, 2001}},
        {"Shevchenko", "Bohdan", {5, 1, 2003}} };

    // Сортування за віком: старший -> молодший
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b)
        { return a.birthdate < b.birthdate; });

    const std::string binFile = "INFO.DAT";
    const std::string txtFile = "INFO.TXT";

    while (true)
    {
        std::cout << "\nМеню:\n"
            << "1 - Показати список студентів\n"
            << "2 - Записати у бінарний файл (RW -> INFO.DAT)\n"
            << "3 - Прочитати з бінарного файлу (RD <- INFO.DAT)\n"
            << "4 - Записати у текстовий файл (RW -> INFO.TXT)\n"
            << "5 - Прочитати з текстового файлу (RD <- INFO.TXT)\n"
            << "0 - Вихід\n"
            << "Ваш вибір: ";
        int choice;
        if (!(std::cin >> choice))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            std::cout << "Список студентів (старший -> молодший):\n";
            printStudents(students);
            break;
        case 2:
            writeBinaryRW(binFile, students);
            break;
        case 3:
            readBinaryRD(binFile);
            break;
        case 4:
            writeTextRW(txtFile, students);
            break;
        case 5:
            readTextRD(txtFile);
            break;
        case 0:
            std::cout << "Вихід.\n";
            return 0;
        default:
            std::cout << "Невірний вибір.\n";
        }
    }
    return 0;
}