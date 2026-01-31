#pragma once
#include <string>
#include <vector>
#include<sstream>
const int max_persons = 1000000;
const int alphabet_size = 256;
struct Date
{
	int day;
	int month;
	int year;
	bool operator > (const Date& date)
	{
		if (year > date.year) {
			return true;
		}
		else  if(year == date.year){
			if (month > date.month) {
				return true;
			}
			else if (month == date.month) {
				if (day > date.day) {
					return true;
				}
				else {
					return false;
				}
			}
			

			
		}
		return false;
		
	

	}
	bool operator < (const Date& date)
	{
		if (year < date.year) {
			return true;
		}
		else  if (year == date.year) {
			if (month < date.month) {
				return true;
			}
			else if (month == date.month) {
				if (day < date.day) {
					return true;
				}
				else {
					return false;
				}
			}



		}
		return false;



	}
};
struct FullName
{
	std::string name;
	std::string middle_name;
	std::string last_name;
	bool operator > (const FullName& full_name) 
	{
		if (name > full_name.name) {
			return true;
		}
		else if (name == full_name.name) {
			if (middle_name > full_name.middle_name) {
				return true;
			}
			else if(middle_name == full_name.middle_name) {
				if (last_name > full_name.last_name) {
					return true;
				}
				else {
					return false;
				}
			}
		}
		return false;

	}
	bool operator < (const FullName& full_name)
	{
		if (name < full_name.name) {
			return true;
		}
		else if (name == full_name.name) {
			if (middle_name < full_name.middle_name) {
				return true;
			}
			else if (middle_name == full_name.middle_name) {
				if (last_name < full_name.last_name) {
					return true;
				}
				else {
					return false;
				}
			}
		}
		return false;

	}
};
struct Data
{
	Date date;
	FullName full_name;
	long int application_number;
	long int line_number;
	std::string description;
	bool operator < (const Data& data)
	{
		// Сначала сравниваем по дате (по убыванию)
		if (application_number < data.application_number) {
			return  false;
		}
		else if (application_number > data.application_number) {
			return  true;
		}
		if (date > data.date) {
			return true;
		}
		else if (date < data.date) {
			return false;
		}
		else {
			// Если даты равны, сравниваем по имени (по возрастанию)
			return full_name < data.full_name;
		}
	};
	bool operator > (const Data& data)
	{
		
		// Сначала сравниваем по дате (по убыванию)
		if (application_number < data.application_number) {
			return  true;
		}
		else if (application_number > data.application_number) {
			return  false;
		}
		else if (date < data.date) {
			return true;
		}
		else if (date > data.date) {
			return false;
		}
		else {
			// Если даты равны, сравниваем по имени (по возрастанию)
			return full_name > data.full_name;
		}
	};
};
std::ostream& operator << (std::ostream& os, FullName& full_name);


std::ostream& operator << (std::ostream& os, Date& date);


std::ostream& operator << (std::ostream& os, Data& data);


Data parser(std::string line ,int number);
std::string getFIOString(const Data& p) {
	return p.full_name.name + "." + p.full_name.middle_name + "." + p.full_name.last_name;
}
// 1. Прямой (наивный) поиск подстроки
int naiveSearch(const std::string& text, const std::string& pattern);
// 2. Алгоритм Бойера-Мура-Хорспула
int boyerMooreHorspoolSearch(const std::string& text, const std::string& pattern);