// idz_algo_2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <iomanip>
#include "sort.h"

using namespace std;
using namespace chrono;

int main()
{
    cout << "Search\n";

    int n;
    cout << "Input n ";
    cin >> n;

  

    string pattern_fio, pattern_desc;
    int need_fio = 0, need_desc = 0;

    cout << "Input patternt ";
    cin.ignore(); // Очищаем буфер
    getline(cin, pattern_fio);

    cout << "How many times ";
    cin >> need_fio;

    // Чтение данных из файла
    ifstream in("data4.txt");
    vector<Data> data;

   
    string line;
    int i = 1;
   

    while (getline(in, line) && i <= n) {
        Data parsed_data = parser(line, i);
        if (parsed_data.line_number != -1) {
            data.push_back(parsed_data);
        }
        i++;

        
    }

    in.close();
  

    // Открываем файлы для вывода результатов
    ofstream out_direct("output_direct.txt");
    ofstream out_bmh("output_bmh.txt");

   

   

    // 1. Прямой поиск
    cout << "Simple Search.\n";
    auto start_direct = high_resolution_clock::now();

    int found_direct = 0;
    for (const auto& item : data) {
        string fio_string = getFIOString(item);

        int count_fio = naiveSearch(fio_string, pattern_fio);
        int count_desc = naiveSearch(item.description, pattern_fio);

        if (count_fio >= need_fio || count_desc >= need_desc) {
            found_direct++;

            // Форматируем дату
            string date_str = to_string(item.date.day) + "." +
                to_string(item.date.month) + "." +
                to_string(item.date.year);

            out_direct << left << setw(10) << item.line_number
                << setw(12) << date_str
                << setw(25) << fio_string
                << setw(15) << item.application_number
                << item.description << endl;
        }
    }

    auto end_direct = high_resolution_clock::now();
    auto duration_direct = duration_cast<milliseconds>(end_direct - start_direct);

    out_direct << string(80, '=') << endl;
    out_direct << "Found: " << found_direct << endl;
    out_direct << "Fix: " << duration_direct.count() << " мс" << endl;

    // 2. Алгоритм Бойера-Мура-Хорспула
    cout << "BMX\n";
    auto start_bmh = high_resolution_clock::now();

    int found_bmh = 0;
    for (const auto& item : data) {
        string fio_string = getFIOString(item);

        int count_fio = boyerMooreHorspoolSearch(fio_string, pattern_fio);
        int count_desc = boyerMooreHorspoolSearch(item.description, pattern_fio);

        if (count_fio >= need_fio && count_desc >= need_desc) {
            found_bmh++;

            // Форматируем дату
            string date_str = to_string(item.date.day) + "." +
                to_string(item.date.month) + "." +
                to_string(item.date.year);

            out_bmh << left << setw(10) << item.line_number
                << setw(12) << date_str
                << setw(25) << fio_string
                << setw(15) << item.application_number
                << item.description << endl;
        }
    }

    auto end_bmh = high_resolution_clock::now();
    auto duration_bmh = duration_cast<milliseconds>(end_bmh - start_bmh);

    out_bmh << string(80, '=') << endl;
    out_bmh << "Found: " << found_bmh << endl;
    out_bmh << "Time: " << duration_bmh.count() << " мс" << endl;

    // Закрываем файлы
    out_direct.close();
    out_bmh.close();


    cout << "Result save in fiele:\n";
    cout << "  - output_direct.txt\n";
    cout << "  - output_bmh.txt\n";
    return 0;
}