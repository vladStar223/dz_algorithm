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
    std::ifstream in("data.txt");
    std::vector<Data> data;
    
    int i = 0;
    if (in.is_open())
    {
        while (std::getline(in, line) && n > i)
        {
            data.push_back(parser(line));
            i = i + 1;
            
        }
    }
    
   
   
    
}
