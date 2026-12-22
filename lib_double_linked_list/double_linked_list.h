// Copyright 2026 eldargm1

#ifndef LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
#define LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class DLinkedList {
  public:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        explicit Node(const T& data_val,
            Node* prev_ptr = nullptr,
            Node* next_ptr = nullptr)
            : data(data_val), prev(prev_ptr), next(next_ptr) {
        }
        Node(const Node&) = default;
        Node(Node&&) = default;
        ~Node() = default;
    };

    template <typename Type>
    class Iterator {
           public:
        explicit Iterator(Type* cur = nullptr, Node* tail = nullptr) noexcept
            : cur_(cur), tail_(tail) {
        }
        Iterator(const Iterator&) noexcept = default;

        auto& operator*() const {
            if (cur_ == nullptr) {
                throw std::out_of_range("Null iterator");
            }
            return cur_->data;
        }

        auto* operator->() const {
            if (cur_ == nullptr) {
                throw std::out_of_range("Dereferencing null iterator");
            }
            return &(cur_->data);
        }

        Iterator& operator=(const Iterator& other) noexcept {
            if (this == &other) {
                return *this;
            }
            cur_ = other.cur_;
            tail_ = other.tail_;
            return *this;
        }

        Iterator& operator++() {
            if (cur_ == nullptr) {
                throw std::out_of_range("Iterator out of range");
            }
            cur_ = cur_->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp(*this);
            ++(*this);
            return temp;
        }

        Iterator& operator--() {
            if (cur_ == nullptr) {
                if (tail_ == nullptr) {
                    throw std::out_of_range("Iterator out of range");
                }
                cur_ = tail_;
                return *this;
            }
            if (cur_->prev == nullptr) {
                throw std::out_of_range("Iterator out of range");
            }
            cur_ = cur_->prev;
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp(*this);
            --(*this);
            return temp;
        }

        Iterator& operator+=(int val) {
            if (val < 0) {
                return *this -= (-val);
            }
            while (val > 0) {
                ++(*this);
                --val;
            }
            return *this;
        }

        Iterator& operator-=(int val) {
            if (val < 0) {
                return *this += (-val);
            }
            while (val > 0) {
                --(*this);
                --val;
            }
            return *this;
        }

        Iterator operator+(int val) const {
            Iterator temp(*this);
            temp += val;
            return temp;
        }

        Iterator operator-(int val) const {
            Iterator temp(*this);
            temp -= val;
            return temp;
        }

        bool operator==(const Iterator& other) const noexcept {
            return cur_ == other.cur_;
        }

        bool operator!=(const Iterator& other) const noexcept {
            return !(*this == other);
        }

           private:
        Type* cur_;
        Node* tail_;
    };

    using List = DLinkedList;
    using iterator = Iterator<Node>;
    using const_iterator = Iterator<const Node>;

    iterator begin() noexcept {
      return iterator(head_, tail_);
    }
    iterator end() noexcept {
      return iterator(nullptr, tail_);
    }

    const_iterator begin() const noexcept {
      return const_iterator(head_, tail_);
    }
    const_iterator end() const noexcept {
      return const_iterator(nullptr, tail_);
    }

    DLinkedList() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    DLinkedList(const DLinkedList& other)
        : head_(nullptr), tail_(nullptr), size_(0) {
        for (Node* cur = other.head_; cur != nullptr; cur = cur->next) {
            push_back(cur->data);
        }
    }

    DLinkedList(DLinkedList&& other) noexcept
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    ~DLinkedList() { clear(); }

    List& operator=(const List& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        for (Node* cur = other.head_; cur != nullptr; cur = cur->next) {
            push_back(cur->data);
        }
        return *this;
    }

    List& operator=(List&& other) noexcept {
        if (this == &other) {
            return *this;
        }
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    void push_front(const T& element) {
        Node* new_node = new Node(element, nullptr, head_);
        if (head_ != nullptr) {
            head_->prev = new_node;
        } else {
            tail_ = new_node;
        }
        head_ = new_node;
        ++size_;
    }

    void push_back(const T& element) {
        Node* new_node = new Node(element, tail_, nullptr);
        if (tail_ != nullptr) {
            tail_->next = new_node;
        } else {
            head_ = new_node;
        }
        tail_ = new_node;
        ++size_;
    }

    Node* insert(const T& element, size_t index) {
        if (index > size_) {
            throw std::out_of_range("Index is out of range");
        }
        if (index == 0) {
            push_front(element);
            return head_;
        }
        if (index == size_) {
            push_back(element);
            return tail_;
        }

        Node* cur = head_;
        for (size_t i = 0; i < index; ++i) {
            cur = cur->next;
        }
        Node* new_node = new Node(element, cur->prev, cur);
        cur->prev->next = new_node;
        cur->prev = new_node;
        ++size_;
        return new_node;
    }

    T pop_front() {
        if (is_empty()) {
            throw std::underflow_error("Can't pop in empty list");
        }
        Node* old_head = head_;
        T popped = old_head->data;
        head_ = head_->next;
        if (head_ != nullptr) {
            head_->prev = nullptr;
        } else {
            tail_ = nullptr;
        }
        delete old_head;
        --size_;
        return popped;
    }

    T pop_back() {
        if (is_empty()) {
            throw std::underflow_error("Can't pop in empty list");
        }
        Node* old_tail = tail_;
        T popped = old_tail->data;
        tail_ = tail_->prev;
        if (tail_ != nullptr) {
            tail_->next = nullptr;
        } else {
            head_ = nullptr;
        }
        delete old_tail;
        --size_;
        return popped;
    }

    T erase(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index is out of range");
        }
        if (index == 0) {
            return pop_front();
        }
        if (index == size_ - 1) {
            return pop_back();
        }

        Node* cur = head_;
        for (size_t i = 0; i < index; ++i) {
            cur = cur->next;
        }
        T popped = cur->data;
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
        delete cur;
        --size_;
        return popped;
    }

    Node* find(const T& element) const noexcept {
        for (Node* cur = head_; cur != nullptr; cur = cur->next) {
            if (cur->data == element) {
                return cur;
            }
        }
        return nullptr;
    }

    size_t size() const noexcept { return size_; }

    bool is_empty() const noexcept { return size_ == 0; }

    T& front() const {
        if (is_empty()) {
            throw std::underflow_error("Can't get front in empty list");
        }
        return head_->data;
    }

    T& back() const {
        if (is_empty()) {
            throw std::underflow_error("Can't get back in empty list");
        }
        return tail_->data;
    }

  private:
    void clear() noexcept {
        Node* cur = head_;
        while (cur != nullptr) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
    }

    Node* head_;
    Node* tail_;
    size_t size_;
};

#endif  // LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
