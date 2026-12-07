#include <iostream>
#include <fstream>

using namespace std;

void CreateBIN(char* fname)   // створення файлу дійсних чисел
{                                   
    ofstream fout(fname, ios::binary);   

    char ch;                        // відповідь користувача – чи продовжувати
    double x;                       
    do
    {
        cout << "enter number: "; cin >> x;      
        fout.write((char*)&x, sizeof(x));        // записали число у файл
        cout << "continue? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    cout << endl;
}

void PrintBIN(char* fname)    // виведення файлу на екран
{
    ifstream fin(fname, ios::binary);        

    double x;                                
    while (fin.read((char*)&x, sizeof(x)))   // поки можна прочитати число
    {
        cout << x << endl;                   
    }
    cout << endl;
}

int CountBIN(char* fname)     // кількість компонент файлу
{
    ifstream f(fname, ios::binary);          

    f.seekg(0, ios::end);                    // встановили вказівник у кінець
    long size = f.tellg();                   // розмір файлу в байтах

    return size / sizeof(double);            // кількість чисел у файлі
}

double MaxBIN(char* fname)    // пошук максимальної компоненти файлу
{                                   
    ifstream f(fname, ios::binary);          

    double x, max = 0;                       
    if (f.read((char*)&x, sizeof(x)))        // перше число вважаємо максимальним
    {
        max = x;
        while (f.read((char*)&x, sizeof(x))) // поки можна прочитати число
            if (x > max)                     
                max = x;                     // якщо більше за максимальне - запам'ятовуємо його
    }
    return max;
}

double MinBIN(char* fname)    // пошук мінімальної компоненти файлу
{                                   
    ifstream f(fname, ios::binary);          

    double x, min = 0;                       
    if (f.read((char*)&x, sizeof(x)))        // перше число вважаємо мінімальним
    {
        min = x;
        while (f.read((char*)&x, sizeof(x))) 
            if (x < min)                     
                min = x;                     // якщо воно менше за мінімальне - запам'ятовуємо його
    }
    return min;
}

double SumBIN(char* fname)    // сума всіх компонент файлу
{
    ifstream f(fname, ios::binary);          

    double x, sum = 0;                       
    while (f.read((char*)&x, sizeof(x)))     
        sum += x;                            // додаємо число до суми

    return sum;
}

double AvgMaxMinBIN(char* fname)  
{
    return (MaxBIN(fname) + MinBIN(fname)) / 2;
}

double AvgAllBIN(char* fname)     
{                                       
    int n = CountBIN(fname);                 // кількість компонент
    if (n == 0)
        return 0;

    return SumBIN(fname) / n;
}

void WriteResultBIN(char* gname, double a, double b) // запис двох чисел у файл g
{                                   
    ofstream g(gname, ios::binary);          

    g.write((char*)&a, sizeof(a));           // перше число
    g.write((char*)&b, sizeof(b));           // друге число
}

void ProcessBIN(char* fname, char* gname)  // з файлу f формує файл g: у нього записуються середнє арифметичне max і min та середнє арифметичне всіх
{                                   
    WriteResultBIN(gname, AvgMaxMinBIN(fname), AvgAllBIN(fname));
}

int main()
{
    char fname[100];                    // ім'я першого файлу
    cout << "enter file name 1: "; cin >> fname;

    CreateBIN(fname);                   // ввели числа файлу з клавіатури
    PrintBIN(fname);                    //вміст першого файлу на екран

    char gname[100];                    // ім'я другого файлу
    cout << "enter file name 2: "; cin >> gname;

    ProcessBIN(fname, gname);           // результуючий файл
    PrintBIN(gname);                   

    return 0;
}