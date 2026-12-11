#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>


using namespace std;
void checkValidInput() {
    if (cin.fail() || cin.get() != '\n')
    {
        throw "Помилка! Введено некоректне значення.";
    }
}
void checkValidParams(int n, double a, double b, double step) {
    if (n < 1 || b < a || step <= 0)
    {
        throw "Помилка введення даних!";
    }
}
double calculate(int n, double x) {
    double y, d;

    if (x <= 0)
    {
        y = 0;
        for (int i = 0; i <= n - 1; i++)
            for (int j = 0; j <= n - 1; j++)
            {
                d = x - i + j;
                if (d > -0.000001 && d < 0.000001)
                    throw "ділення на 0";
                y = y + 1.0 / d;
            }
    }
    else
    {
        y = 1;
        for (int i = 1; i <= n; i++)
            y = y * (1.0 / x - 1.0 / i);
    }

    if (y > -0.000001 && y < 0.000001)
        y = 0;

    return y;
}
int main() {
    setlocale(LC_ALL, "ukrainian");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    cout << "Update for Git lab \n";



    int n, choice;
    double a, b, step, x, y;
    string filename;
    string allResults = "";

    try
    {
        cout << "Оберіть спосіб введення (1 - клавіатура, 2 - файл): ";
        cin >> choice;
        checkValidInput();

        if (choice == 1)
        {
            cout << "Введіть n>=1, n=";
            cin >> n;
            checkValidInput();

            cout << "Введіть початок проміжку a=";
            cin >> a;
            checkValidInput();

            cout << "Введіть кінець проміжку b=";
            cin >> b;
            checkValidInput();

            cout << "Введіть крок step=";
            cin >> step;
            checkValidInput();
        }
        else if (choice == 2)
        {
            cout << "Введіть ім'я файлу (наприклад, input.txt): ";
            cin >> filename;

            ifstream fin(filename);
            if (!fin.is_open())
                throw "Помилка! Файл не знайдено.";

            fin >> n >> a >> b >> step;
            if (fin.fail())
                throw "Помилка читання даних з файлу!";

            fin.close();
        }
        else
        {
            throw "Помилка! Невірний вибір.";
        }

        checkValidParams(n, a, b, step);

        for (x = a; x <= b + 0.000001; x = x + step)
        {
            if (x > -0.000001 && x < 0.000001)
                x = 0;

            string line;
            try
            {
                y = calculate(n, x);
                line = "x = " + to_string(x) + "; y = " + to_string(y);
            }
            catch (const char* ex)
            {
                line = "x = " + to_string(x) + "; y = " + ex;
            }

            cout << line << endl;
            allResults = allResults + line + "\n";
        }

        cout << "Зберегти результати у файл? (1 - так, 0 - ні): ";
        cin >> choice;
        if (choice == 1)
        {
            cout << "Введіть ім'я файлу для збереження (наприклад, out.txt): ";
            cin >> filename;

            ofstream fout(filename);
            if (!fout.is_open())
            {
                cout << "Помилка! Не вдалося відкрити файл для запису." << endl;
            }
            else
            {
                fout << allResults;
                fout.close();
                cout << "Дані успішно збережено!" << endl;
            }
        }
    }
    catch (const char* ex)
    {
        cout << ex << endl;
        return -1;
    }
    catch (...)
    {
        cout << "Невідома помилка" << endl;
        return -2;
    }

    return 0;
}