#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <ctime>

using namespace std;

void task1()
{
    string s = "01234";
    for(int i = s.size() - 1; i >= 0; i-- )
        std::cout<<s[i]<<std::endl;
}

unsigned long long factorial(int n)
{
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i)
        result *= i;
    return result;
}

const int repeats = 10000000;

void task2()
{
    volatile int n = 10;
    unsigned long long sink = 0;
    
    clock_t start = clock();
    for (int i = 0; i < repeats; ++i)
        sink += factorial(n);
    clock_t end = clock();

    double seconds = static_cast<double>(end - start) / CLOCKS_PER_SEC;

    cout << "time: " << seconds << endl;
}

void Func(string name)
{
    (void)name;
    volatile int n = 10;
    volatile unsigned long long sink = 0;
    for (int i = 0; i < repeats; ++i)
        sink += factorial(n);
}

void task3()
{    
    auto s1 = chrono::steady_clock::now();
    Func("seq1");
    Func("seq2");
    auto e1 = chrono::steady_clock::now();
    double seq = chrono::duration<double>(e1-s1).count();

    auto s2 = chrono::steady_clock::now();
    thread t1(Func, "t1");
    thread t2(Func, "t2");
    t1.join();
    t2.join();
    auto e2 = chrono::steady_clock::now();
    double par = chrono::duration<double>(e2-s2).count();
    cout << "seq: " << seq << endl;
    cout << "par: " << par << endl;
    if (seq < par)
        cout << "seq is faster";
    else
        cout << "par is faster";
}

void main()
{
    cout << "Task 1:" << endl;
    task1();
    cout << endl << "Task 2:" << endl;
    task2();
    cout << endl << "Task 3:" << endl;
    task3();
}