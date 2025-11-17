#include "PerformanceTester.h"
#include <iostream>
#include <iomanip>

std::vector<std::vector<long long>> PerformanceTester::results;

long long PerformanceTester::test_single_thread(const std::string& filename, ThreadSafeData& data) {
    auto start = std::chrono::high_resolution_clock::now();

    process_file(filename, data);

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

long long PerformanceTester::test_two_threads(const std::vector<std::string>& filenames, ThreadSafeData& data) {
    auto start = std::chrono::high_resolution_clock::now();

    std::thread t1(process_file, filenames[0], std::ref(data));
    std::thread t2(process_file, filenames[1], std::ref(data));

    t1.join();
    t2.join();

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

long long PerformanceTester::test_three_threads(const std::vector<std::string>& filenames, ThreadSafeData& data) {
    auto start = std::chrono::high_resolution_clock::now();

    std::thread t1(process_file, filenames[0], std::ref(data));
    std::thread t2(process_file, filenames[1], std::ref(data));
    std::thread t3(process_file, filenames[2], std::ref(data));

    t1.join();
    t2.join();
    t3.join();

    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
}

void PerformanceTester::run_all_tests() {
    std::cout << "\n=== Running Performance Tests ===" << std::endl;

    results.resize(3, std::vector<long long>(3, 0));

    const int TEST_RUNS = 3;

    std::vector<std::string> single_files = {
        "test_variant_a.txt",
        "test_equal_b.txt",
        "test_string_heavy_c.txt"
    };

    std::vector<std::string> thread_files_2 = {
        "test_thread2_file1.txt",
        "test_thread2_file2.txt"
    };

    std::vector<std::string> thread_files_3 = {
        "test_thread3_file1.txt",
        "test_thread3_file2.txt",
        "test_thread3_file3.txt"
    };

    for (int file_idx = 0; file_idx < 3; ++file_idx) {
        std::cout << "Testing file type " << (file_idx + 1) << std::endl;

        long long total_time_1 = 0;
        for (int run = 0; run < TEST_RUNS; ++run) {
            ThreadSafeData data;
            total_time_1 += test_single_thread(single_files[file_idx], data);
        }
        results[0][file_idx] = total_time_1 / TEST_RUNS;

        long long total_time_2 = 0;
        for (int run = 0; run < TEST_RUNS; ++run) {
            ThreadSafeData data;
            total_time_2 += test_two_threads(thread_files_2, data);
        }
        results[1][file_idx] = total_time_2 / TEST_RUNS;

        long long total_time_3 = 0;
        for (int run = 0; run < TEST_RUNS; ++run) {
            ThreadSafeData data;
            total_time_3 += test_three_threads(thread_files_3, data);
        }
        results[2][file_idx] = total_time_3 / TEST_RUNS;
    }
}

void PerformanceTester::print_results_table() {
    std::cout << "\n=== Performance Results (ms) ===" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << std::setw(15) << "Threads/Files"
        << std::setw(15) << "Variant A"
        << std::setw(15) << "Equal Dist"
        << std::setw(15) << "String Heavy" << std::endl;
    std::cout << std::string(60, '-') << std::endl;

    const char* thread_labels[] = { "1 Thread", "2 Threads", "3 Threads" };

    for (int i = 0; i < 3; ++i) {
        std::cout << std::setw(15) << thread_labels[i];
        for (int j = 0; j < 3; ++j) {
            std::cout << std::setw(15) << results[i][j];
        }
        std::cout << std::endl;
    }
    std::cout << std::string(60, '=') << std::endl;
}