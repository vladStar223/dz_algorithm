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

    std::ifstream in("data.txt");
    std::vector<Data> data;
    

    if (in.is_open())
    {
        while (std::getline(in, line))
        {
            data.push_back(parser(line));
            if (data.size() > 50) {
                break;
            }
        }
    }
    int n = data.size();
    in.close();
    std::vector<Data> data1 = data;
   // auto start = std::chrono::high_resolution_clock::now();
    //quick_sort(data, n);
    //auto stop = std::chrono::high_resolution_clock::now();
    auto start1 = std::chrono::high_resolution_clock::now();
    double_track(data1, n);
    auto stop1 = std::chrono::high_resolution_clock::now();
   // auto duration = std::chrono::duration_cast<std::chrono::seconds>(stop - start);
    auto duration1 = std::chrono::duration_cast<std::chrono::seconds>(stop1 - start1);
    std::ofstream out1;
    std::ofstream out2;
    out1.open("output1.txt");
    out2.open("output2.txt");

    if (out1.is_open())
    {
        /*
        out1 << "Time" << std::endl;
        out1 << duration.count() << std::endl;
        for (int i = 0; i < n; i++)
        {
            out1 << data[i];
        }
        */
    }
    if (out2.is_open())
    {
        out2 << "Time" << std::endl;
        out2 << duration1.count() << std::endl;
        for (int i = 0; i < n; i++)
        {
            out2 << data1[i];
        }
    }
    out1.close();
    out2.close();
   
    
}
