#include "sort.h"



std::ostream& operator<<(std::ostream& os, FullName& full_name)
{
	return os << full_name.name << "." << full_name.middle_name << "." << full_name.last_name;
}

std::ostream& operator<<(std::ostream& os, Date& date)
{
	std::string day;
	std::string moth;
	if (date.day < 10) {
		day = "0" + std::to_string(date.day);
	}
	else {
		day = std::to_string(date.day);
	}
	if (date.month < 10) {
		moth = "0" + std::to_string(date.month);
	}
	else {
		moth = std::to_string(date.month);
	}
	return os << day << "." << moth << "." << date.year;
}

std::ostream& operator<<(std::ostream& os, Data& data)
{
	return os << data.date <<" " << data.full_name << data.application_number<<data.description<<"\n";
}

std::string trim(const std::string& str) {
	size_t first = str.find_first_not_of(' ');
	if (first == std::string::npos) return "";
	size_t last = str.find_last_not_of(' ');
	return str.substr(first, (last - first + 1));
}

Data parser(std::string line, int number)
{
	Data data;

	// Удаляем начальные и конечные пробелы
	line = trim(line);
	std::istringstream ss(line);
	char dot; 
	ss >> data.date.day >> dot >> data.date.month >> dot >> data.date.year;
	std::string name_part;
	ss >> name_part;
	std::istringstream name_stream(name_part);
	std::string temp;
	std::getline(name_stream, data.full_name.last_name, '.');
	std::getline(name_stream, data.full_name.name, '.');
	std::getline(name_stream, data.full_name.middle_name, '.');
	
	ss >> data.application_number;
	data.line_number = number;
	// Читаем остаток строки как описание
	std::string remaining;
	std::getline(ss, remaining);

	// Обрезаем пробелы в начале и конце описания
	data.description = trim(remaining);
	return data;
}

int naiveSearch(const std::string& text, const std::string& pattern)
{
	
		int count = 0;
		int n = text.length();
		int m = pattern.length();

		if (m == 0 || n < m) return 0;

		for (int i = 0; i <= n - m; i++) {
			bool found = true;
			for (int j = 0; j < m; j++) {
				if (text[i + j] != pattern[j]) {
					found = false;
					break;
				}
			}
			if (found) {
				count++;
			}
		}

		return count;
	
}

int boyerMooreHorspoolSearch(const std::string& text, const std::string& pattern)
{
	int n = text.length();
	int m = pattern.length();

	if (m == 0 || n < m) return 0;

	// Создаем таблицу смещений
	int badChar[alphabet_size];

	// Инициализируем все смещения длиной шаблона
	for (int i = 0; i < alphabet_size; i++) {
		badChar[i] = m;
	}

	// Заполняем таблицу для символов шаблона
	for (int i = 0; i < m - 1; i++) {
		badChar[(unsigned char)pattern[i]] = m - 1 - i;
	}

	int count = 0;
	int i = 0;

	while (i <= n - m) {
		int j = m - 1;

		// Сравниваем с конца шаблона
		while (j >= 0 && pattern[j] == text[i + j]) {
			j--;
		}

		if (j < 0) {
			// Найдено совпадение
			count++;
			i++; // Сдвигаем на 1 для поиска следующего вхождения
		}
		else {
			// Сдвигаем по таблице
			i += badChar[(unsigned char)text[i + m - 1]];
		}
	}

	return count;
}

std::string getFIOString(const Data& p) {
	return p.full_name.name + "." + p.full_name.middle_name + "." + p.full_name.last_name;
}
