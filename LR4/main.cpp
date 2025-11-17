#include "TestFileGenerator.h"
#include "PerformanceTester.h"
#include <iostream>

int main() {
    std::cout << "=== Laboratory Work Variant 15 ===" << std::endl;

    // 1. Генерація тестових файлів
    std::cout << "\nStep 1: Generating test files..." << std::endl;
    TestFileGenerator::generate_all_test_files();

    // 2. Аналіз розподілів (опційно)
    std::cout << "\nStep 2: Analyzing file distributions..." << std::endl;
    analyze_file_distribution("test_variant_a.txt");
    analyze_file_distribution("test_equal_b.txt");
    analyze_file_distribution("test_string_heavy_c.txt");

    // 3. Запуск тестів продуктивності
    std::cout << "\nStep 3: Running performance tests..." << std::endl;
    PerformanceTester::run_all_tests();

    // 4. Вивід результатів
    PerformanceTester::print_results_table();

    std::cout << "\n=== Program finished ===" << std::endl;
    return 0;
}