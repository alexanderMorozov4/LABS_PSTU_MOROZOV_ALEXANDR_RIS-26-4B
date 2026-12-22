#include <iostream>
#include <clocale>
#include <cstdio>
#include <cstring>
using namespace std;

// структура "Сотрудник"
struct Sotrudnik
{
    char fio[60];
    char dolzh[40];
    int year;
    int zp;
};

// открывает файл, при ошибке пишет сообщение
FILE *otkryt(const char *name, const char *mode)
{
    FILE *f;
    f = fopen(name, mode);
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << name << endl;
    }
    return f;
}

// вводит с клавиатуры одну запись
Sotrudnik vvod()
{
    Sotrudnik a;
    cout << "ФИО: ";
    cin.getline(a.fio, 60);
    cout << "Должность: ";
    cin.getline(a.dolzh, 40);
    cout << "Год рождения: ";
    cin >> a.year;
    cout << "Зарплата: ";
    cin >> a.zp;
    cin.ignore(100, '\n');
    return a;
}

// формирование файла из 5 записей
void sozdanie(const char *name)
{
    FILE *f;
    Sotrudnik a;
    int i;
    f = otkryt(name, "wb");
    if (f == NULL)
        return;
    for (i = 1; i <= 5; i++)
    {
        a = vvod();
        fwrite(&a, sizeof(Sotrudnik), 1, f);
    }
    if (ferror(f))
    {
        cout << "Ошибка записи в файл" << endl;
    }
    fclose(f);
}

// печать файла
void pechat(const char *name)
{
    FILE *f;
    Sotrudnik a;
    int i = 0;
    f = otkryt(name, "rb");
    if (f == NULL)
        return;
    while (fread(&a, sizeof(Sotrudnik), 1, f) == 1)
    {
        i++;
        cout << i << ". " << a.fio << ", " << a.dolzh << ", " << a.year << ", " << a.zp << endl;
    }
    if (ferror(f))
    {
        cout << "Ошибка чтения файла" << endl;
    }
    fclose(f);
}

// поиск записи по фамилии, возвращает номер записи или 0
int poisk(const char *name, const char *fam)
{
    FILE *f;
    Sotrudnik a;
    int i = 0;
    int len = strlen(fam);
    f = otkryt(name, "rb");
    if (f == NULL)
        return 0;
    while (fread(&a, sizeof(Sotrudnik), 1, f) == 1)
    {
        i++;
        if (strncmp(a.fio, fam, len) == 0 && a.fio[len] == ' ')
        {
            fclose(f);
            return i;
        }
    }
    fclose(f);
    return 0;
}

// число записей в файле, при ошибке возвращает -1
int kolvo(const char *name)
{
    FILE *f;
    long n;
    f = otkryt(name, "rb");
    if (f == NULL)
        return -1;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fclose(f);
    return n / sizeof(Sotrudnik);
}

// удаление записи с указанной фамилией, запись идет во вспомогательный файл
void udalenie(const char *name, const char *fam)
{
    FILE *f, *t;
    Sotrudnik a;
    int i = 0, k;
    k = poisk(name, fam);
    if (k == 0)
    {
        cout << "Такой фамилии в файле нет" << endl;
        return;
    }
    f = otkryt(name, "rb");
    if (f == NULL)
        return;
    t = otkryt("tmp.dat", "wb");
    if (t == NULL)
    {
        fclose(f);
        return;
    }
    while (fread(&a, sizeof(Sotrudnik), 1, f) == 1)
    {
        i++;
        if (i != k)
        {
            fwrite(&a, sizeof(Sotrudnik), 1, t);
        }
    }
    if (ferror(t))
    {
        cout << "Ошибка записи в файл" << endl;
    }
    fclose(f);
    fclose(t);
    remove(name);
    rename("tmp.dat", name);
}

// добавление новой записи после записи с номером num
void dobavlenie(const char *name, int num)
{
    FILE *f, *t;
    Sotrudnik a, b;
    int i = 0, n;
    n = kolvo(name);
    if (num < 1 || num > n)
    {
        cout << "Записи с таким номером нет" << endl;
        return;
    }
    b = vvod();
    f = otkryt(name, "rb");
    if (f == NULL)
        return;
    t = otkryt("tmp.dat", "wb");
    if (t == NULL)
    {
        fclose(f);
        return;
    }
    while (fread(&a, sizeof(Sotrudnik), 1, f) == 1)
    {
        i++;
        fwrite(&a, sizeof(Sotrudnik), 1, t);
        if (i == num)
        {
            fwrite(&b, sizeof(Sotrudnik), 1, t);
        }
    }
    if (ferror(t))
    {
        cout << "Ошибка записи в файл" << endl;
    }
    fclose(f);
    fclose(t);
    remove(name);
    rename("tmp.dat", name);
}

int main()
{
    setlocale(LC_ALL, "Russian");
    const char *name = "sotr.dat";
    int num;
    char fam[60];
    sozdanie(name);
    cout << "Исходный файл:" << endl;
    pechat(name);
    cout << "Фамилия удаляемого сотрудника: ";
    cin >> fam;
    udalenie(name, fam);
    cout << "Файл после удаления:" << endl;
    pechat(name);
    cout << "Номер записи, после которой добавить: ";
    cin >> num;
    cin.ignore(100, '\n');
    dobavlenie(name, num);
    cout << "Файл после добавления:" << endl;
    pechat(name);
    return 0;
}
