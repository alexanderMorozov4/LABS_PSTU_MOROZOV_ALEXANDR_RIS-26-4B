#include <iostream>
#include <clocale>
#include <cstring>
using namespace std;

// ищет самое длинное и самое короткое слово, возвращает число слов
int poisk(char *s, char *dl, char *kr)
{
    char w[256];
    int i = 0, len, k = 0;
    int maxl = 0, minl = 256;
    while (s[i] != '.' && s[i] != '\0')
    {
        while (s[i] == ' ')
        {
            i++;
        }
        len = 0;
        while (s[i] != ' ' && s[i] != '.' && s[i] != '\0')
        {
            w[len] = s[i];
            len++;
            i++;
        }
        w[len] = '\0';
        if (len > 0)
        {
            k++;
            if (len > maxl)
            {
                maxl = len;
                strcpy(dl, w);
            }
            if (len < minl)
            {
                minl = len;
                strcpy(kr, w);
            }
        }
    }
    return k;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    char s[256], dl[256], kr[256];
    int k;
    cout << "Введите текст, в конце поставьте точку:" << endl;
    cin.getline(s, 256);
    k = poisk(s, dl, kr);
    if (k == 0)
    {
        cout << "В тексте нет слов" << endl;
        return 0;
    }
    cout << "Самое длинное слово: " << dl << endl;
    cout << "Самое короткое слово: " << kr << endl;
    return 0;
}
