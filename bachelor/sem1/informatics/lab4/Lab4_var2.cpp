#include <iostream>
#include <clocale>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");

    const int maxn = 30;
    int a[maxn];
    int n = 10;
    int i, j, x;

    srand(42);

    // Заполняем массив случайными числами от -5 до 5
    for (i = 0; i < n; i++) {
        a[i] = rand() % 11 - 5;
    }

    cout << "Исходный массив: ";
    for (i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;

    // Удаляем только первый элемент, равный нулю
    for (i = 0; i < n; i++) {
        if (a[i] == 0) {
            for (j = i; j < n - 1; j++) {
                a[j] = a[j + 1];
            }
            n--;
            break;
        }
    }

    // После каждого четного элемента вставляем его значение плюс 2
    i = 0;
    while (i < n && n < maxn) {
        if (a[i] % 2 == 0) {
            x = a[i] + 2;
            for (j = n; j > i + 1; j--) {
                a[j] = a[j - 1];
            }
            a[i + 1] = x;
            n++;
            i += 2;
        } else {
            i++;
        }
    }

    cout << "Итоговый массив: ";
    for (i = 0; i < n; i++) {
        cout << a[i] << " ";
    }
    cout << endl;

    return 0;
}
