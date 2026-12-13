#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <string>

class SimpleMutex
{
    std::atomic<bool> locked = false;

public:
    void lock()
    {
        bool expected = false;
        while (!locked.compare_exchange_weak(expected, true))
        {
            expected = false;
            std::this_thread::yield();
        }
    }

    void unlock()
    {
        locked.store(false);
    }
};

struct State
{
    int dishes[3] = {3000, 3000, 3000};
    int eaten[3] = {0, 0, 0};
    bool dead[3] = {false, false, false};
    int phase = 0;
    bool finished = false;
    std::string result;
    SimpleMutex m;
};

void cook(State& state, int efficiency_factor, std::chrono::steady_clock::time_point end_time)
{
    while (true)
    {
        state.m.lock();

        if (state.finished)
        {
            state.m.unlock();
            break;
        }

        if (std::chrono::steady_clock::now() >= end_time)
        {
            state.finished = true;
            state.result = "Kyk sacked himself: 5 days passed";
            state.m.unlock();
            break;
        }

        if (state.phase == 0)
        {
            for (int i = 0; i < 3; ++i)
            {
                state.dishes[i] += efficiency_factor;
            }
            state.phase = 1;
        }

        state.m.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void fat_guy(State& state, int number, int gluttony)
{
    while (true)
    {
        state.m.lock();

        if (state.finished)
        {
            state.m.unlock();
            break;
        }

        if (state.phase == number + 1)
        {
            if (state.dead[number])
            {
                ++state.phase;
            }
            else if (state.dishes[number] < gluttony)
            {
                state.eaten[number] += state.dishes[number];
                state.dishes[number] = 0;
                state.finished = true;
                state.result = "Kyk sacked: nuggets are gone from a dish";
            }
            else
            {
                state.dishes[number] -= gluttony;
                state.eaten[number] += gluttony;

                if (state.eaten[number] > 10000)
                {
                    state.dead[number] = true;
                }

                ++state.phase;

                if (state.dead[0] && state.dead[1] && state.dead[2])
                {
                    state.finished = true;
                    state.result = "Kyk didn't recieve his salary: fat guys burst";
                }
            }

            if (state.phase == 4)
            {
                state.phase = 0;
            }
        }

        state.m.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void run_case(std::string name, int efficiency_factor, int gluttony)
{
    State state;
    auto end_time = std::chrono::steady_clock::now() + std::chrono::seconds(5);

    std::cout << "\n" << name << "\n";
    std::cout << "efficiency_factor=" << efficiency_factor
              << ", gluttony=" << gluttony << "\n";

    std::thread cook_thread(cook, std::ref(state), efficiency_factor, end_time);
    std::thread guy1(fat_guy, std::ref(state), 0, gluttony);
    std::thread guy2(fat_guy, std::ref(state), 1, gluttony);
    std::thread guy3(fat_guy, std::ref(state), 2, gluttony);

    cook_thread.join();
    guy1.join();
    guy2.join();
    guy3.join();

    std::cout << state.result << "\n";
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "Fat guy " << i + 1 << ": ate " << state.eaten[i]
                  << ", dish=" << state.dishes[i]
                  << ", burst=" << (state.dead[i] ? "yes" : "no") << "\n";
    }
}

int main()
{
    run_case("Cook sacked", 1, 4000);
    run_case("Cook didn't recieve his salary", 1200, 1100);
    run_case("Cook sacked himself", 3, 1);
    return 0;
}
