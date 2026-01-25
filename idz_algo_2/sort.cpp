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
	return os << data.date <<" " << data.full_name << data.application_number<<"\n";
}

Data parser(std::string line, int number)
{
	Data data;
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
	return data;
}


// Однородный бинарный поиск первого вхождения
long int binary_search_first(const std::vector<Data>& arr, int target) {
	int left = -1;               
	int right = arr.size();       
	while (right - left > 1) {
		int mid = left + (right - left) / 2;

		if (arr[mid].application_number < target) {
			left = mid;           
		}
		else {
			right = mid;          
		}
	}
	if (right < arr.size() && arr[right].application_number == target) {
		return arr[right].line_number; // Возращаем номер строки
	}

	return -1;  // не найдено
}
