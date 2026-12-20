#include <iostream>
#include <fstream>
#include <cctype>

using namespace std;

// Формує бінарний файл з символами
void CreateCharFile(const string& filename)
{
    ofstream file(filename, ios::binary);
    if (!file)
    {
        cout << "Не вдалося створити файл.\n";
        return;
    }

    int n;
    cout << "Кількість символів: ";
    cin >> n;

    char ch;
    for (int i = 0; i < n; i++)
    {
        cout << "Символ " << i + 1 << ": ";
        cin >> ch;
        file.write(&ch, sizeof(ch));
    }
    file.close();
    cout << "Файл створено.\n";
}

// Копіює в інший файл символи, після яких стоїть цифра
void CopyBeforeDigit(const string& inputName, const string& outputName)
{
    ifstream in(inputName, ios::binary);
    ofstream out(outputName, ios::binary);
    if (!in || !out)
    {
        cout << "Помилка відкриття файлів.\n";
        return;
    }

    char current, next;
    if (!in.read(&current, sizeof(current)))
    {
        in.close();
        out.close();
        return;
    }

    while (in.read(&next, sizeof(next)))
    {
        if (isdigit(next))
            out.write(&current, sizeof(current));
        current = next;
    }
    in.close();
    out.close();
}

// Виводить вміст файлу символів
void PrintCharFile(const string& filename)
{
    ifstream file(filename, ios::binary);
    if (!file)
    {
        cout << "Файл порожній.\n";
        return;
    }

    cout << "Вміст файлу: ";
    char ch;
    while (file.read(&ch, sizeof(ch)))
        cout << ch << " ";
    cout << endl;
    file.close();
}

int main()
{
    string inputFile, outputFile;
    cout << "Ім’я вхідного файлу: ";
    cin >> inputFile;
    cout << "Ім’я результуючого файлу: ";
    cin >> outputFile;

    CreateCharFile(inputFile);
    CopyBeforeDigit(inputFile, outputFile);

    cout << "\nРезультуючий файл:\n";
    PrintCharFile(outputFile);

    return 0;
}
