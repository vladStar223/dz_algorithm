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
	return os << data.date <<" " << data.full_name << "\n";
}

Data parser(std::string line)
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
	return data;
}

int partition(std::vector<Data>& arr, int left,int right)
{
	
	Data pivot = arr[left];
	int i = left + 1;
	int j = right;
	while (i <= j) {
		while (i <= right && arr[i]<pivot) {
			i++;
		}
		while (j>= left + 1 && arr[j] > pivot) {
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
	quick_sort_S(arr,0, size-1);
}
void double_track(std::vector<Data>& arr, int size) {
	
	int n = size;
	if (n <= 1) return;

	std::vector<Data> temp(2 * n);  // Буфер
	int left = n;
	int right = n;
	// Добавляем элемент первый
	temp[n] = arr[0];

	for (int i = 1; i < n; i++) {
		Data current = arr[i];

		if (current < temp[left]) {
			left--;
			temp[left] = current;
		}
		else if (current > temp[right]) {
			right++;
			temp[right] = current;
		}
		else {
			// Бин поиск
			int low = left;
			int high = right;

			while (low <= high) {
				int mid = low + (high - low) / 2;
				if (temp[mid] > current) {
					high = mid - 1;
				}
				else {
					low = mid + 1;
				}
			}

			// Сдвигаем
			for (int j = right; j >= low; j--) {
				temp[j + 1] = temp[j];
			}

			temp[low] = current;
			right++;
		}
	}

	// Копируем обратно
	for (int i = 0; i < n; i++) {
		arr[i] = temp[left + i];
	}
}
