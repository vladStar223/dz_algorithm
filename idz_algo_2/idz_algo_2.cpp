// idz_algo_2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <string>
#include <iostream>
using namespace std;
int main()
{
    std::cout << "Программа поиска подстрок в данных\n";

    int n;
    std::cout << "Введите количество строк для обработки (n): ";
    std::cin >> n;

    if (n < 10) {
        cout << "n должно быть не меньше 10\n";
        return 1;
    }

    std::string pattern_fio, pattern_desc;
    int need_fio = 0, need_desc = 0;

    std::cout << "\n=== Поиск по полю ФИО ===" << endl;
    std::cout << "Введите шаблон для поиска в ФИО: ";
    std::cin.ignore(); // Очищаем буфер
    std::getline(std::cin, pattern_fio);

    std::cout << "Сколько раз должен встречаться шаблон в ФИО: ";
    std::cin >> need_fio;

    std::cout << "\n=== Поиск по полю Описание ===" << endl;
    std::cout << "Введите шаблон для поиска в описании: ";
    std::cin.ignore();
    std::getline(std::cin, pattern_desc);

    cout << "Сколько раз должен встречаться шаблон в описании: ";
    cin >> need_desc;

    // Чтение данных из файла
    ifstream in("data4.txt");
    vector<Data> data;

    if (!in.is_open()) {
        cout << "Ошибка открытия файла data4.txt\n";
        return 1;
    }

    string line;
    int i = 1;
    cout << "\nЧтение и парсинг данных...\n";

    while (getline(in, line) && i <= n) {
        Data parsed_data = parser(line, i);
        if (parsed_data.line_number != -1) { // Проверяем успешность парсинга
            data.push_back(parsed_data);
        }
        i++;

        // Прогресс каждые 10000 строк
        if (i % 10000 == 0) {
            cout << "Обработано строк: " << i << endl;
        }
    }

    in.close();
    cout << "Загружено " << data.size() << " записей\n\n";

    // Открываем файлы для вывода результатов
    ofstream out_direct("output_direct.txt");
    ofstream out_bmh("output_bmh.txt");

    if (!out_direct.is_open() || !out_bmh.is_open()) {
        cout << "Ошибка создания выходных файлов\n";
        return 1;
    }

    // Заголовки таблиц
    out_direct << left << setw(10) << "№ строки"
        << setw(12) << "Дата"
        << setw(25) << "ФИО"
        << setw(15) << "Номер заявки"
        << "Описание" << endl;
    out_direct << string(80, '=') << endl;

    out_bmh << left << setw(10) << "№ строки"
        << setw(12) << "Дата"
        << setw(25) << "ФИО"
        << setw(15) << "Номер заявки"
        << "Описание" << endl;
    out_bmh << string(80, '=') << endl;

    // 1. Прямой поиск
    cout << "Выполнение прямого поиска...\n";
    auto start_direct = high_resolution_clock::now();

    int found_direct = 0;
    for (const auto& item : data) {
        string fio_string = getFIOString(item);

        int count_fio = naiveSearch(fio_string, pattern_fio);
        int count_desc = naiveSearch(item.description, pattern_desc);

        if (count_fio >= need_fio && count_desc >= need_desc) {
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
    out_direct << "Найдено записей: " << found_direct << endl;
    out_direct << "Время поиска: " << duration_direct.count() << " мс" << endl;

    // 2. Алгоритм Бойера-Мура-Хорспула
    cout << "Выполнение поиска алгоритмом Бойера-Мура-Хорспула...\n";
    auto start_bmh = high_resolution_clock::now();

    int found_bmh = 0;
    for (const auto& item : data) {
        std::string fio_string = getFIOString(item);

        int count_fio = boyerMooreHorspoolSearch(fio_string, pattern_fio);
        int count_desc = boyerMooreHorspoolSearch(item.description, pattern_desc);

        if (count_fio >= need_fio && count_desc >= need_desc) {
            found_bmh++;

            // Форматируем дату
            std::string date_str = to_string(item.date.day) + "." +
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
    out_bmh << "Найдено записей: " << found_bmh << endl;
    out_bmh << "Время поиска: " << duration_bmh.count() << " мс" << endl;

    // Закрываем файлы
    out_direct.close();
    out_bmh.close();

    // Вывод результатов в консоль
    cout << "\n========================================\n";
    cout << "РЕЗУЛЬТАТЫ ПОИСКА:\n";
    cout << "========================================\n";
    cout << "Прямой поиск:\n";
    cout << "  Найдено записей: " << found_direct << endl;
    cout << "  Время выполнения: " << duration_direct.count() << " мс\n";
    cout << endl;
    cout << "Бойер-Мур-Хорспул:\n";
    cout << "  Найдено записей: " << found_bmh << endl;
    cout << "  Время выполнения: " << duration_bmh.count() << " мс\n";
    cout << endl;
    cout << "Результаты сохранены в файлы:\n";
    cout << "  - output_direct.txt\n";
    cout << "  - output_bmh.txt\n";

    return 0;
}