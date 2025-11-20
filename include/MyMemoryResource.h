#pragma once

#include <iostream>
#include <memory_resource>
#include <list>
#include <concepts>
#include <memory>
#include <exception>
#include <algorithm>



class MyMemoryResource : public std::pmr::memory_resource {
    struct MemoryBlock {
        size_t offset{0};  // Смещение от начала буфера
        size_t size{0};    // Размер блока
    };

    static constexpr size_t BUFFER_SIZE{4096};  // Размер буфера в байтах
    char memory_buffer[BUFFER_SIZE];           // Буфер для хранения данных
    std::list<MemoryBlock> used_blocks;      // Список занятых блоков

public:
    MyMemoryResource() = default;
    ~MyMemoryResource();

    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
};