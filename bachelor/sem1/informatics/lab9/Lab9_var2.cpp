#include <iostream>
#include <clocale>
#include <cstdio>
#include <cstring>
using namespace std;

// открывает файл, при ошибке пишет сообщение
// режим b нужен, чтобы результат не зависел от системы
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

// формирование файла: 10 строк с клавиатуры
void sozdanie(const char *name)
{
    FILE *f;
    char s[255];
    int i;
    f = otkryt(name, "wb");
    if (f == NULL)
        return;
    cout << "Введите 10 строк:" << endl;
    for (i = 1; i <= 10; i++)
    {
        cin.getline(s, 255);
        fputs(s, f);
        fputs("\n", f);
    }
    if (ferror(f))
    {
        cout << "Ошибка записи в файл" << endl;
    }
    fclose(f);
}

// печать файла с номерами строк
void pechat(const char *name)
{
    FILE *f;
    char s[255];
    int i = 0;
    f = otkryt(name, "rb");
    if (f == NULL)
        return;
    while (fgets(s, 255, f) != NULL)
    {
        i++;
        cout << i << ". " << s;
    }
    if (ferror(f))
    {
        cout << "Ошибка чтения файла" << endl;
    }
    fclose(f);
}

// копирование в name2 строк из name1, которые начинаются с буквы "А"
void kopirovanie(const char *name1, const char *name2)
{
    FILE *f1, *f2;
    char s[255];
    const char *bukva = "А";
    int len = strlen(bukva);
    f1 = otkryt(name1, "rb");
    if (f1 == NULL)
        return;
    f2 = otkryt(name2, "wb");
    if (f2 == NULL)
    {
        fclose(f1);
        return;
    }
    while (fgets(s, 255, f1) != NULL)
    {
        if (strncmp(s, bukva, len) == 0)
        {
            fputs(s, f2);
        }
    }
    if (ferror(f2))
    {
        cout << "Ошибка записи в файл" << endl;
    }
    fclose(f1);
    fclose(f2);
}

// число слов в файле, при ошибке возвращает -1
int slov(const char *name)
{
    FILE *f;
    char s[255];
    char *p;
    int k = 0;
    f = otkryt(name, "rb");
    if (f == NULL)
        return -1;
    while (fgets(s, 255, f) != NULL)
    {
        p = strtok(s, " \n");
        while (p != NULL)
        {
            k++;
            p = strtok(NULL, " \n");
        }
    }
    fclose(f);
    return k;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    const char *name1 = "F1.txt";
    const char *name2 = "F2.txt";
    sozdanie(name1);
    cout << "Файл F1:" << endl;
    pechat(name1);
    kopirovanie(name1, name2);
    cout << "Файл F2:" << endl;
    pechat(name2);
    cout << "Слов в F2: " << slov(name2) << endl;
    return 0;
}
