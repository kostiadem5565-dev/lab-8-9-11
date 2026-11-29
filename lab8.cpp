#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <clocale>

using namespace std;

struct Person
{
    char fio[60];
    char address[80];
    char phone[25];
    int age;
};

Person inputPerson()
{
    Person p;
    cout << "Введите ФИО: ";
    cin.getline(p.fio, 60);
    cout << "Введите домашний адрес: ";
    cin.getline(p.address, 80);
    cout << "Введите номер телефона: ";
    cin.getline(p.phone, 25);
    cout << "Введите возраст: ";
    cin >> p.age;
    cin.ignore();
    return p;
}

void createFile(const char* filename)
{
    int n;
    cout << "Введите количество записей (не менее 5): ";
    cin >> n;
    cin.ignore();

    FILE* f = fopen(filename, "wb");
    if (f == NULL)
    {
        perror("Ошибка открытия файла для записи");
        exit(1);
    }

    for (int i = 0; i < n; i++)
    {
        cout << endl << "Запись № " << i + 1 << ":" << endl;
        Person p = inputPerson();
        fwrite(&p, sizeof(Person), 1, f);
        if (ferror(f))
        {
            perror("Ошибка записи в файл");
            fclose(f);
            exit(2);
        }
    }

    fclose(f);
}

void printFile(const char* filename)
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL)
    {
        perror("Ошибка открытия файла для чтения");
        exit(3);
    }

    Person p;
    int num = 1;
    while (fread(&p, sizeof(Person), 1, f) == 1)
    {
        cout << num << ". ФИО: " << p.fio
             << " | Адрес: " << p.address
             << " | Телефон: " << p.phone
             << " | Возраст: " << p.age << endl;
        num++;
    }

    if (ferror(f))
    {
        perror("Ошибка чтения из файла");
        fclose(f);
        exit(4);
    }

    fclose(f);
}

bool isTargetAge(Person p, int targetAge)
{
    return p.age == targetAge;
}

void deleteByAge(const char* filename, int targetAge)
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL)
    {
        perror("Ошибка открытия исходного файла");
        exit(5);
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        perror("Ошибка создания вспомогательного файла");
        fclose(f);
        exit(6);
    }

    Person p;
    while (fread(&p, sizeof(Person), 1, f) == 1)
    {
        if (!isTargetAge(p, targetAge))
        {
            fwrite(&p, sizeof(Person), 1, temp);
            if (ferror(temp))
            {
                perror("Ошибка записи во вспомогательный файл");
                fclose(f);
                fclose(temp);
                exit(7);
            }
        }
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.dat", filename);
}

void addAfterNumber(const char* filename, int targetNum)
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL)
    {
        perror("Ошибка открытия исходного файла");
        exit(8);
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL)
    {
        perror("Ошибка создания вспомогательного файла");
        fclose(f);
        exit(9);
    }

    Person p;
    int num = 1;
    bool inserted = false;

    while (fread(&p, sizeof(Person), 1, f) == 1)
    {
        fwrite(&p, sizeof(Person), 1, temp);
        if (num == targetNum)
        {
            cout << endl << "Введите данные нового человека:" << endl;
            Person newP = inputPerson();
            fwrite(&newP, sizeof(Person), 1, temp);
            inserted = true;
        }
        if (ferror(temp))
        {
            perror("Ошибка записи во вспомогательный файл");
            fclose(f);
            fclose(temp);
            exit(10);
        }
        num++;
    }

    if (!inserted)
    {
        cout << "Элемент с номером " << targetNum << " не найден." << endl;
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.dat", filename);
}

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    const char* filename = "people.dat";

    createFile(filename);

    cout << endl << "Содержимое сформированного файла:" << endl;
    printFile(filename);

    int delAge;
    cout << endl << "Введите возраст для удаления записей: ";
    cin >> delAge;
    cin.ignore();

    deleteByAge(filename, delAge);

    cout << endl << "Содержимое файла после удаления записей с возрастом " << delAge << ":" << endl;
    printFile(filename);

    int afterNum;
    cout << endl << "Введите номер элемента, после которого добавить новую запись: ";
    cin >> afterNum;
    cin.ignore();

    addAfterNumber(filename, afterNum);

    cout << endl << "Итоговое содержимое файла:" << endl;
    printFile(filename);

    return 0;
}