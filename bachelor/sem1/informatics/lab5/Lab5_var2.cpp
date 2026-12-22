#include <iostream>
#include <iomanip>
#include <clocale>
using namespace std;

const int N = 6;
const int M = 4;

// ввод массива с клавиатуры
void vvod(int a[][M])
{
    int i, j;
    cout << "Введите " << N << " строк по " << M << " числа:" << endl;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            cin >> a[i][j];
        }
    }
}

// печать массива
void pechat(int a[][M])
{
    int i, j;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            cout << setw(4) << a[i][j];
        }
        cout << endl;
    }
}

// обмен строк с номерами i и j
void obmen(int a[][M], int i, int j)
{
    int k, t;
    for (k = 0; k < M; k++)
    {
        t = a[i][k];
        a[i][k] = a[j][k];
        a[j][k] = t;
    }
}

// сортировка строк по третьему столбцу (по возрастанию)
void sortirovka(int a[][M])
{
    int i, j, m;
    for (i = 0; i < N - 1; i++)
    {
        m = i;
        for (j = i + 1; j < N; j++)
        {
            if (a[j][2] < a[m][2])
            {
                m = j;
            }
        }
        if (m != i)
        {
            obmen(a, i, m);
        }
    }
}

int main()
{
    setlocale(LC_ALL, "Russian");
    int a[N][M];
    vvod(a);
    cout << "Исходный массив:" << endl;
    pechat(a);
    sortirovka(a);
    cout << "Отсортирован по третьему столбцу:" << endl;
    pechat(a);
    return 0;
}
