#pragma once

#include "ThreadSafeData.h"
#include <string>
#include <chrono>
#include <vector>
#include <thread>

class PerformanceTester {
public:
    // Тестування для різної кількості потоків
    static long long test_single_thread(const std::string& filename, ThreadSafeData& data);
    static long long test_two_threads(const std::vector<std::string>& filenames, ThreadSafeData& data);
    static long long test_three_threads(const std::vector<std::string>& filenames, ThreadSafeData& data);

    // Запуск всіх тестів
    static void run_all_tests();

    // Вивід результатів у вигляді таблиці
    static void print_results_table();

private:
    static std::vector<std::vector<long long>> results;

    // Видалено статичні вектори файлів - тепер використовуються глобальні імена
};