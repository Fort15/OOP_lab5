#pragma once

#include <memory>
#include <iterator>
#include <concepts>


template <class T, class allocator_type>
    requires std::is_default_constructible_v<T> && 
             std::is_same_v<allocator_type, std::pmr::polymorphic_allocator<T>>
class DualLinkedList {
private:
    struct Node {
        T value;
        Node* prev{nullptr};
        Node* next{nullptr};
    };

    // Аллокатор для Node
    using NodeAlloc = typename std::allocator_traits<allocator_type>::template rebind_alloc<Node>;

    NodeAlloc node_allocator_;  
    Node* head_{nullptr};
    Node* tail_{nullptr};
    std::size_t size_{0};

public:
    explicit DualLinkedList(allocator_type alloc = {}) : node_allocator_(alloc) {}

    void push_front(const T& value) {
        Node* node = node_allocator_.allocate(1);  
        std::allocator_traits<NodeAlloc>::construct(node_allocator_, node, value);
        node->next = head_;
        if (head_) head_->prev = node;
        else tail_ = node;
        head_ = node;
        ++size_;
    }

    void push_back(const T& value) {
        Node* node = node_allocator_.allocate(1);
        std::allocator_traits<NodeAlloc>::construct(node_allocator_, node, value);

        node->prev = tail_; 
        if (tail_) tail_->next = node; 
        else head_ = node;            

        tail_ = node; 
        ++size_;
    }

    void pop_front() {
        if (!head_) return;
        Node* old = head_;
        head_ = head_->next;
        if (head_) head_->prev = nullptr;
        else tail_ = nullptr;

        std::allocator_traits<NodeAlloc>::destroy(node_allocator_, old);
        node_allocator_.deallocate(old, 1); 
        --size_;
    }

    void pop_back() {
        if (!tail_) return;
        Node* old = tail_;
        tail_ = tail_->prev; 

        if (tail_) tail_->next = nullptr;
        else head_ = nullptr;            

        std::allocator_traits<NodeAlloc>::destroy(node_allocator_, old);
        node_allocator_.deallocate(old, 1); 
        --size_;
    }

    void clear() {
        while (head_) pop_front();
    }

    bool empty() const {return size_ == 0;}
    std::size_t size() {return size_;}

    class iterator {
    public:
        Node* node_{nullptr};
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;
        using iterator_category = std::forward_iterator_tag;

        explicit iterator(Node* n) : node_(n) {}
        iterator() = default;

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &node_->value; }
        iterator& operator++() { node_ = node_ ? node_->next : nullptr; return *this; }
        bool operator==(const iterator& it) const { return node_ == it.node_; }
        bool operator!=(const iterator& it) const { return !(*this == it); }
    };

    iterator begin() { return iterator(head_); }
    iterator end() { return iterator(nullptr); }

    iterator insert(iterator pos, const T& value) {
        Node* existing_node = pos.node_;
        
        if (!existing_node) {
            push_back(value);
            return iterator(tail_); 
        }

        Node* new_node = node_allocator_.allocate(1);
        std::allocator_traits<NodeAlloc>::construct(node_allocator_, new_node, value);

        Node* prev_node = existing_node->prev;
        
        new_node->next = existing_node; 
        new_node->prev = prev_node;     


        existing_node->prev = new_node;
        
        if (prev_node) {
            prev_node->next = new_node;
        } else {
            head_ = new_node;
        }
        
        ++size_;
        return iterator(new_node); 
    }

    iterator erase(iterator pos) {
        Node* to_erase = pos.node_;
        if (!to_erase) return end(); 

        Node* next_node = to_erase->next;
        Node* prev_node = to_erase->prev;

        if (prev_node) {
            prev_node->next = next_node;
        } else {
            head_ = next_node;
        }

        if (next_node) {
            next_node->prev = prev_node;
        } else {
            tail_ = prev_node;
        }
        
        std::allocator_traits<NodeAlloc>::destroy(node_allocator_, to_erase);
        node_allocator_.deallocate(to_erase, 1);
        --size_;

        return iterator(next_node);
    }

    ~DualLinkedList() {
        clear();  
    }
};