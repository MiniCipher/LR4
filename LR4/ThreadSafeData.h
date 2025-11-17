#pragma once
#include <string>
#include <mutex>
#include <stdexcept>

class ThreadSafeData {
private:
    int field0 = 0;
    int field1 = 0;
    mutable std::mutex mtx0;
    mutable std::mutex mtx1;

public:
    // Конструктори
    ThreadSafeData();
    ThreadSafeData(int init0, int init1);

    // Основні операції
    int read(int field_index) const;
    void write(int field_index, int value);

    // Перетворення в рядок
    operator std::string() const;
    std::string to_string() const;

    // Заборона копіювання
    ThreadSafeData(const ThreadSafeData&) = delete;
    ThreadSafeData& operator=(const ThreadSafeData&) = delete;

    // Дозвіл на переміщення
    ThreadSafeData(ThreadSafeData&&) = default;
    ThreadSafeData& operator=(ThreadSafeData&&) = default;
};

// Функція для обробки команд з файлу
void process_file(const std::string& filename, ThreadSafeData& data);
