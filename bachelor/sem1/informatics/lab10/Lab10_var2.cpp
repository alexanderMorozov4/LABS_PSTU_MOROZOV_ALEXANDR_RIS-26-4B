#include <iostream>
#include <clocale>
#include <cstdlib>
#include <ctime>
using namespace std;

int n;

// формирование массива из n случайных чисел от 0 до 9
int *sozdanie()
{
    int *a;
    int i;
    a = new int[n];
    for (i = 0; i < n; i++)
    {
        a[i] = rand() % 10;
    }
    return a;
}

// печать массива
void pechat(int *a, const char *s)
{
    int i;
    cout << s << endl;
    for (i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;
}

// поиск первого элемента с ключом key, возвращает индекс или -1
int poisk(int *a, int key)
{
    int i;
    for (i = 0; i < n; i++)
    {
        if (a[i] == key)
        {
            return i;
        }
    }
    return -1;
}

// удаление элемента с ключом key, строим новый массив
int *udalenie(int *a, int key)
{
    int *b;
    int i, k;
    k = poisk(a, key);
    if (k == -1)
    {
        cout << "Элемента с таким ключом нет" << endl;
        return a;
    }
    b = new int[n - 1];
    for (i = 0; i < k; i++)
    {
        b[i] = a[i];
    }
    for (i = k + 1; i < n; i++)
    {
        b[i - 1] = a[i];
    }
    delete[] a;
    n--;
    return b;
}

// добавление элемента с ключом x в конец массива
int *dobavlenie(int *a, int x)
{
    int *b;
    int i;
    b = new int[n + 1];
    for (i = 0; i < n; i++)
    {
        b[i] = a[i];
    }
    b[n] = x;
    delete[] a;
    n++;
    return b;
}

// удаление массива из памяти
void ochistka(int *a)
{
    delete[] a;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));
    int key, x;
    int *a;
    cout << "Размер массива: ";
    cin >> n;
    if (n < 1)
    {
        cout << "Неверный размер" << endl;
        return 1;
    }
    a = sozdanie();
    pechat(a, "Исходный массив:");
    cout << "Ключ удаляемого элемента: ";
    cin >> key;
    a = udalenie(a, key);
    pechat(a, "После удаления:");
    cout << "Ключ нового элемента: ";
    cin >> x;
    a = dobavlenie(a, x);
    pechat(a, "После добавления:");
    ochistka(a);
    return 0;
}
