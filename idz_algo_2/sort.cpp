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


// ќднородный бинарный поиск первого вхождени€
long int binary_search_first(const std::vector<Data>& arr, int target, int& steps) {

		int left = -1;
		int right = arr.size();
		steps = 0;

		

		while (right - left > 1) {
			steps++;
			int mid = left + (right - left) / 2;

			if (arr[mid].application_number > target) {
				left = mid;                
			}
			else {
				right = mid;          
			}
		}

		if (right < arr.size() && arr[right].application_number == target) {
			return right; // индекс найденного элемента
		}

		return -1;  // не найдено
	
}

int linear_search_with_barrier(std::vector<Data>& arr, int barrier, int key, int& steps) {
	steps = 0;

	

	
	Data original_last = arr[barrier - 1];

	
	arr[barrier - 1].application_number = key;


	int i = 0;
	while (arr[i].application_number != key) {
		i++;
		steps++;
	}

	
	arr[barrier - 1] = original_last;

	
	if (i < barrier - 1) {
		
		steps++;  
		return i;
	}

	
	steps++; 

	
	if (original_last.application_number == key) {
		return barrier - 1;
	}

	// Ёлемент не найден
	return -1;
}

int partition(std::vector<Data>& arr, int left, int right)
{

	Data pivot = arr[left];
	int i = left + 1;
	int j = right;
	while (i <= j) {
		while (i <= right && arr[i] < pivot) {
			i++;
		}
		while (j >= left + 1 && arr[j] > pivot) {
			j--;
		}
		if (i <= j) {
			std::swap(arr[i], arr[j]);
			i++;
			j--;
		}
	}
	std::swap(arr[left], arr[j]);
	return j;

}
void quick_sort_S(std::vector<Data>& arr, int left, int right)
{
	if (left < right) {
		int p = partition(arr, left, right);
		quick_sort_S(arr, left, p - 1);
		quick_sort_S(arr, p + 1, right);
	}

}
void quick_sort(std::vector<Data>& arr, int size)
{
	quick_sort_S(arr, 0, size - 1);
}