#pragma once
#include <string>
#include <vector>
#include<sstream>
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
	bool operator < (const Data& data)
	{
		// —начала сравниваем по дате (по убыванию)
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
			// ≈сли даты равны, сравниваем по имени (по возрастанию)
			return full_name < data.full_name;
		}
	};
	bool operator > (const Data& data)
	{
		
		// —начала сравниваем по дате (по убыванию)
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
			// ≈сли даты равны, сравниваем по имени (по возрастанию)
			return full_name > data.full_name;
		}
	};
};
std::ostream& operator << (std::ostream& os, FullName& full_name);


std::ostream& operator << (std::ostream& os, Date& date);


std::ostream& operator << (std::ostream& os, Data& data);


Data parser(std::string line ,int number);
long int binary_search_first(const std::vector<Data>& arr, int target, int& steps);
int linear_search_with_barrier(std::vector<Data>& arr, int barrier, int key, int& steps);
void quick_sort(std::vector<Data>& arr, int size);
void quick_sort_S(std::vector<Data>& arr, int left, int right);
int partition(std::vector<Data>& arr, int left, int right);
