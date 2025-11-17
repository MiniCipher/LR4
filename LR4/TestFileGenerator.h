#pragma once
#include <string>
#include <map>
#include <random> 

class TestFileGenerator {
private:
    std::random_device rd;
    std::mt19937 gen;

    std::string get_operation_by_probability(double rand_val,
        const std::map<std::string, double>& probs);

public:
    TestFileGenerator();

    void generate_file(const std::string& filename,
        const std::map<std::string, double>& probabilities,
        int operation_count = 10000);

    // Додано: методи для генерації всіх необхідних файлів
    static void generate_all_test_files();
};

// Функції для роботи з файлами
void analyze_file_distribution(const std::string& filename);