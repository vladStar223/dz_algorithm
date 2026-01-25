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
    
   
   
    
}
