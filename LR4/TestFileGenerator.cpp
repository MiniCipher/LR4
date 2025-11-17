#include "TestFileGenerator.h"
#include <iostream>
#include <fstream>
#include <random>
#include <iomanip>
#include <stdexcept>
#include <cmath>

TestFileGenerator::TestFileGenerator() : gen(rd()) {}

void TestFileGenerator::generate_file(const std::string& filename,
    const std::map<std::string, double>& probabilities,
    int operation_count) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    double total_prob = 0.0;
    for (const auto& prob : probabilities) {
        total_prob += prob.second;
    }

    if (std::abs(total_prob - 100.0) > 0.001) {
        std::cerr << "Warning: Probabilities sum to " << total_prob
            << "%, expected 100%" << std::endl;
    }

    std::uniform_real_distribution<> dis(0.0, 100.0);

    for (int i = 0; i < operation_count; ++i) {
        double rand_val = dis(gen);
        std::string operation = get_operation_by_probability(rand_val, probabilities);
        file << operation << "\n";
    }

    file.close();
    std::cout << "Generated file: " << filename
        << " with " << operation_count << " operations" << std::endl;
}

std::string TestFileGenerator::get_operation_by_probability(double rand_val,
    const std::map<std::string, double>& probs) {
    double current_range = 0.0;

    if (rand_val < (current_range += probs.at("read0"))) {
        return "read 0";
    }
    else if (rand_val < (current_range += probs.at("write0"))) {
        return "write 0 1";
    }
    else if (rand_val < (current_range += probs.at("read1"))) {
        return "read 1";
    }
    else if (rand_val < (current_range += probs.at("write1"))) {
        return "write 1 1";
    }
    else {
        return "string";
    }
}

void analyze_file_distribution(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Cannot open file for analysis: " << filename << std::endl;
        return;
    }

    std::map<std::string, int> operation_count;
    int total_operations = 0;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty()) {
            operation_count[line]++;
            total_operations++;
        }
    }
    file.close();

    std::cout << "\n=== Analysis of " << filename << " ===" << std::endl;
    std::cout << "Total operations: " << total_operations << std::endl;
    std::cout << "Operation distribution:" << std::endl;

    for (const auto& op_count : operation_count) {
        const std::string& op = op_count.first;
        int count = op_count.second;
        double percentage = (static_cast<double>(count) / total_operations) * 100.0;
        std::cout << std::setw(12) << op << ": " << std::setw(6) << count
            << " (" << std::fixed << std::setprecision(2) << percentage << "%)" << std::endl;
    }
}

void TestFileGenerator::generate_all_test_files() {
    TestFileGenerator generator;

    std::cout << "=== Generating Test Files for Variant 15 ===" << std::endl;

    std::map<std::string, double> prob_variant = {
        {"read0", 10.0}, {"write0", 5.0}, {"read1", 50.0},
        {"write1", 10.0}, {"string", 25.0}
    };

    generator.generate_file("test_variant_a.txt", prob_variant, 10000);
    generator.generate_file("test_equal_b.txt",
        { {"read0", 20.0}, {"write0", 20.0}, {"read1", 20.0}, {"write1", 20.0}, {"string", 20.0} },
        10000);
    generator.generate_file("test_string_heavy_c.txt",
        { {"read0", 5.0}, {"write0", 5.0}, {"read1", 5.0}, {"write1", 5.0}, {"string", 80.0} },
        10000);

    std::cout << "\n=== Generating Files for Multi-thread Testing ===" << std::endl;

    generator.generate_file("test_thread2_file1.txt", prob_variant, 5000);
    generator.generate_file("test_thread2_file2.txt", prob_variant, 5000);

    generator.generate_file("test_thread3_file1.txt", prob_variant, 3333);
    generator.generate_file("test_thread3_file2.txt", prob_variant, 3333);
    generator.generate_file("test_thread3_file3.txt", prob_variant, 3334);
}