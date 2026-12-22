#include <iostream>
#include <clocale>
#include <cstdio>
using namespace std;

// элемент списка
struct point
{
    int key;
    point *next;
};

// добавление элемента с ключом key в конец списка
point *v_konec(point *first, int key)
{
    point *p, *q;
    p = new point;
    p->key = key;
    p->next = NULL;
    if (first == NULL)
    {
        return p;
    }
    q = first;
    while (q->next != NULL)
    {
        q = q->next;
    }
    q->next = p;
    return first;
}

// создание списка из n элементов, ключи вводятся с клавиатуры
point *sozdanie()
{
    point *first = NULL;
    int n, i, x;
    cout << "Сколько элементов: ";
    cin >> n;
    for (i = 1; i <= n; i++)
    {
        cout << "Ключ " << i << ": ";
        cin >> x;
        first = v_konec(first, x);
    }
    return first;
}

// печать списка
void pechat(point *first, const char *s)
{
    point *p;
    cout << s << endl;
    if (first == NULL)
    {
        cout << "Список пустой" << endl;
        return;
    }
    p = first;
    while (p != NULL)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// удаление первого элемента с ключом key
point *udalenie(point *first, int key)
{
    point *p, *q;
    if (first == NULL)
    {
        cout << "Список пустой" << endl;
        return first;
    }
    if (first->key == key)
    {
        p = first;
        first = first->next;
        delete p;
        return first;
    }
    q = first;
    while (q->next != NULL && q->next->key != key)
    {
        q = q->next;
    }
    if (q->next == NULL)
    {
        cout << "Элемента с таким ключом нет" << endl;
        return first;
    }
    p = q->next;
    q->next = p->next;
    delete p;
    return first;
}

// добавление элемента с ключом x перед первым элементом с ключом key
point *dobavlenie(point *first, int key, int x)
{
    point *p, *q;
    if (first == NULL)
    {
        cout << "Список пустой" << endl;
        return first;
    }
    if (first->key == key)
    {
        p = new point;
        p->key = x;
        p->next = first;
        return p;
    }
    q = first;
    while (q->next != NULL && q->next->key != key)
    {
        q = q->next;
    }
    if (q->next == NULL)
    {
        cout << "Элемента с таким ключом нет" << endl;
        return first;
    }
    p = new point;
    p->key = x;
    p->next = q->next;
    q->next = p;
    return first;
}

// запись списка в двоичный файл
void zapis(point *first, const char *name)
{
    FILE *f;
    point *p;
    f = fopen(name, "wb");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << name << endl;
        return;
    }
    p = first;
    while (p != NULL)
    {
        fwrite(&p->key, sizeof(int), 1, f);
        p = p->next;
    }
    if (ferror(f))
    {
        cout << "Ошибка записи в файл" << endl;
    }
    fclose(f);
}

// уничтожение списка, возвращает NULL
point *unichtozhenie(point *first)
{
    point *p;
    while (first != NULL)
    {
        p = first;
        first = first->next;
        delete p;
    }
    return first;
}

// восстановление списка из файла
point *vosstanovlenie(const char *name)
{
    FILE *f;
    point *first = NULL;
    int x;
    f = fopen(name, "rb");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << name << endl;
        return first;
    }
    while (fread(&x, sizeof(int), 1, f) == 1)
    {
        first = v_konec(first, x);
    }
    if (ferror(f))
    {
        cout << "Ошибка чтения файла" << endl;
    }
    fclose(f);
    return first;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    point *first;
    int key, x;
    first = sozdanie();
    pechat(first, "Исходный список:");
    cout << "Ключ удаляемого элемента: ";
    cin >> key;
    first = udalenie(first, key);
    pechat(first, "После удаления:");
    cout << "Добавить перед элементом с ключом: ";
    cin >> key;
    cout << "Ключ нового элемента: ";
    cin >> x;
    first = dobavlenie(first, key, x);
    pechat(first, "После добавления:");
    zapis(first, "spisok.dat");
    first = unichtozhenie(first);
    pechat(first, "После уничтожения:");
    first = vosstanovlenie("spisok.dat");
    pechat(first, "Восстановленный список:");
    first = unichtozhenie(first);
    return 0;
}
