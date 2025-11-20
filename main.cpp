#include <iostream>
#include <string>
#include "include/MyMemoryResource.h"
#include "include/DualLinkedList.h"

int main() {
    // 1. Создание memory_resource и аллокатора
    std::cout << "\n1. Создание memory_resource:\n";
    MyMemoryResource resource_int;
    std::pmr::polymorphic_allocator<int> alloc_int(&resource_int);
    std::cout << "Аллокатор создан\n";

    // 2. Тест с int
    std::cout << "\n2. Создание списка int:\n";
    DualLinkedList<int, std::pmr::polymorphic_allocator<int>> list(alloc_int);
    list.push_front(10); // [10]
    list.push_back(20);  // [10, 20]
    list.push_front(30); // [30, 10, 20]
    list.push_back(40);  // [30, 10, 20, 40]
    list.push_back(50); // [30, 10, 20, 40, 50]
    list.push_back(60); // [30, 10, 20, 40, 50, 60]
    std::cout << "   Список: ";
    for (int x : list) std::cout << x << " ";
    std::cout << "\n";

    // 3. Переиспользование
    std::cout << "\n3. Проверка переиспользования:\n";
    std::cout << "\nУдаление элементов (front и back):\n";
    list.pop_front(); // Удаляем 30. Список: [10, 20, 40, 50, 60]
    list.pop_back();  // Удаляем 60. Список: [10, 20, 40, 50]

    std::cout << "\nВставка во второй элемент и переиспользование памяти\n";
    auto it1 = list.begin();
    ++it1;
    list.insert(it1, 5); // [10, 5, 20, 40, 50].

    auto it2 = list.begin();
    ++it2;
    ++it2;
    list.erase(it2); // Удаляем 20. Список: [10, 5, 40, 50]
    std::cout << "Теперь: ";
    for (int x : list) std::cout << x << " ";
    std::cout << "\n";


    // Аллокатор для point
    struct Point { int x, y; std::string name; };
    MyMemoryResource resource_point;
    std::pmr::polymorphic_allocator<Point> alloc_point(&resource_point);

    // 4. Тест с point
    std::cout << "\n4. Создание списка с point (int, int, string):\n";
    DualLinkedList<Point, std::pmr::polymorphic_allocator<Point>> points(alloc_point);
    points.push_front(Point{1, 1, "A"});        // [A]
    points.push_back(Point{0, 0, "Ghoul"});     // [A, GHOUL]
    auto it3 = points.begin();
    ++it3;
    points.insert(it3, Point{5, 5, "ZXC"});     // [A, ZXC, GHOUL]
    points.push_back(Point{123, -123, "LOL"});  // [A, ZXC, GHOUL, LOL]
    points.push_front(Point{228, 1337, "hz"});  // [hz, A, ZXC, GHOUL, LOL]

    points.pop_back();                          // [hz, A, ZXC, GHOUL]
    
    auto it4 = points.begin();
    ++it4;
    points.erase(it4);                          // [hz, ZXC, GHOUL]

    points.push_back(Point{11, 22, "last"});    // [hz, ZXC, GHOUL, last]
    points.push_back(Point{11, 22, "last"});    // [hz, ZXC, GHOUL, last, last]
    
    std::cout << "Список Points:\n";
    for (const auto& p : points) {
        std::cout << "   (" << p.x << "," << p.y << ") \"" << p.name << "\"\n";
    }


    std::cout << "\n=== ДЕМОНСТРАЦИЯ ЗАВЕРШЕНА ===\n";
    return 0;
}