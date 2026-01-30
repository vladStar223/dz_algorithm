// idz_algo_2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include "sort.h"
#include <vector>
#include <chrono>

int main()
{
    std::cout << "Hello World!\n";
    std::string line;
    int n;
    std::cout << "Input n" << std::endl;
    std::cin >> n;
    int key;
    std::cout << "Input key" << std::endl;
    std::cin >> key;
    std::ifstream in("data3.txt");
    std::vector<Data> data;
   
    int i = 1;
    if (in.is_open())
    {
        while (std::getline(in, line) && n >= i)
        {
            data.push_back(parser(line,i));
            i = i + 1;
            
        }
    }
    std::cout << "Linear_search_with_barrier" << std::endl;
    int steps_linear = 0;
    int index1 = linear_search_with_barrier(data, data.size(), key, steps_linear);
    if (index1 == -1) {
        std::cout << "Key does not find" << std::endl;
    }
    else {
        std::cout << "Key in file" << std::endl;
        std::cout << "Line " <<data[index1].line_number  <<std::endl;
        std::cout << "Steps " <<steps_linear << std::endl;
    }
    std::cout << "Binary_search_first" << std::endl;
    int steps_binary = 0;
    quick_sort(data, data.size());
    int index2 = binary_search_first(data,key,steps_binary);
    if (index2 == -1) {
        std::cout << "Key does not find" << std::endl;
    }
    else {
        std::cout << "Key in file" << std::endl;
        std::cout << "Line " << data[index2].line_number << std::endl;
        std::cout << "Steps " << steps_binary << std::endl;
    }
}
