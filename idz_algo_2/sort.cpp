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
		moth = "0" + std::to_string(date.day);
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
void double_track(std::vector<Data> &arr, int size)
{
	int n = arr.size();
	if (n <= 1) return;

	// Шаг 1: Создаем временный массив (циклический буфер)
	std::vector<Data> temp(n);

	// Инициализируем указатели на начало и конец отсортированной части
	int first = 0;  // Указывает на первый элемент в отсортированной части
	int last = 0;   // Указывает на последний элемент в отсортированной части

	// Помещаем первый элемент исходного массива в буфер
	temp[0] = arr[0];

	// Шаг 2: Обрабатываем остальные элементы
	for (int i = 1; i < n; i++) {
		Data current = arr[i];

		// СЛУЧАЙ 1: Элемент меньше всех в отсортированной части
		// Вставляем в начало
		if (current < temp[first]) {
			first = (first - 1 + n) % n;  // Сдвигаем начало влево (циклически)
			temp[first] = current;
		}
		// СЛУЧАЙ 2: Элемент больше всех в отсортированной части  
		// Вставляем в конец
		else if (current > temp[last]) {
			last = (last + 1);        // Сдвигаем конец вправо (циклически)
			temp[last] = current;
		}
		// СЛУЧАЙ 3: Элемент должен быть в середине
		// Вставляем между существующими элементами
		else {
			// Находим позицию для вставки, двигаясь от конца к началу
			int j = last;

			// Сдвигаем все элементы, большие чем current, вправо
			while (current < temp[j]) {
				int next_pos = (j + 1) % n;
				temp[next_pos] = temp[j];
				j = (j - 1 + n) % n;
			}

			// Вставляем current на найденную позицию
			int insert_pos = (j + 1) % n;
			temp[insert_pos] = current;
			last = (last + 1) % n;  // Расширяем конец отсортированной части
		}
	}

	// Шаг 3: Копируем из временного массива обратно в исходный
	// Учитываем циклическую природу буфера
	for (int i = 0; i < n; i++) {
		arr[i] = temp[(first + i) % n];
	}
	
}
