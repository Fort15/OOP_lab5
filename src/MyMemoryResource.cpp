#include "../include/MyMemoryResource.h"

void* MyMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    size_t allocation_offset = 0;

    for (const MemoryBlock& block : used_blocks) {
        // Проверяем, помещается ли блок перед текущим занятым блоком
        if ((allocation_offset + bytes <= block.offset) || 
            (allocation_offset >= block.offset + block.size)) {
            break;
        } else {
            // Перемещаемся за текущий блок
            allocation_offset = block.offset + block.size;      // [offset, size)
        }
    }

    // Проверяем, помещается ли блок в буфер
    if (allocation_offset + bytes >= BUFFER_SIZE) {
        throw std::bad_alloc();
    }

    used_blocks.emplace_back(allocation_offset, bytes);

    used_blocks.sort([](const MemoryBlock& a, const MemoryBlock& b) {
        return a.offset < b.offset;
    });

    std::cout << "   Выделение: смещение " << allocation_offset << ", размер " << bytes << " байт" << std::endl;

    return memory_buffer + allocation_offset;
}

void MyMemoryResource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    std::cout << "   Освобождение: адрес " << ptr << ", размер " << bytes << " байт" << std::endl;
            
    // Поиск блока по указателю
    for (auto it = used_blocks.begin(); it != used_blocks.end(); ++it) {
        if (ptr == memory_buffer + it->offset) {
            used_blocks.erase(it);
            return;
        }
    }
    throw std::logic_error("Попытка освобождения не выделенного блока");
}

bool MyMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

MyMemoryResource::~MyMemoryResource() {
    if (!used_blocks.empty()) {
        std::cerr << "[!] Внимание: " << used_blocks.size()
                  << "блок(ов) не освобождено.\n";
    } else {
        std::cout << "Вся память освобождена.\n\n";
    }
}