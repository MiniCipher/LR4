#include "ThreadSafeData.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Реалізація конструкторів
ThreadSafeData::ThreadSafeData() = default;

ThreadSafeData::ThreadSafeData(int init0, int init1) : field0(init0), field1(init1) {}

// Реалізація методу читання
int ThreadSafeData::read(int field_index) const {
    if (field_index == 0) {
        std::lock_guard<std::mutex> lock(mtx0);
        return field0;
    }
    else if (field_index == 1) {
        std::lock_guard<std::mutex> lock(mtx1);
        return field1;
    }
    else {
        throw std::invalid_argument("Invalid field index: " + std::to_string(field_index));
    }
}

// Реалізація методу запису
void ThreadSafeData::write(int field_index, int value) {
    if (field_index == 0) {
        std::lock_guard<std::mutex> lock(mtx0);
        field0 = value;
    }
    else if (field_index == 1) {
        std::lock_guard<std::mutex> lock(mtx1);
        field1 = value;
    }
    else {
        throw std::invalid_argument("Invalid field index: " + std::to_string(field_index));
    }
}

// Реалізація перетворення в рядок
ThreadSafeData::operator std::string() const {
    std::lock_guard<std::mutex> lock0(mtx0);
    std::lock_guard<std::mutex> lock1(mtx1);
    return "Field0: " + std::to_string(field0) +
        ", Field1: " + std::to_string(field1);
}

// Реалізація методу to_string
std::string ThreadSafeData::to_string() const {
    return static_cast<std::string>(*this);
}

// Реалізація функції обробки файлу
void process_file(const std::string& filename, ThreadSafeData& data) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "read") {
            int field_index;
            iss >> field_index;
            data.read(field_index);
        }
        else if (command == "write") {
            int field_index, value;
            iss >> field_index >> value;
            data.write(field_index, value);
        }
        else if (command == "string") {
            std::string result = static_cast<std::string>(data);
            // Для демонстрації можна розкоментувати:
            // std::cout << "String result: " << result << std::endl;
        }
    }
}