// Copyright 2026 eldargm1

#ifndef LIB_SINGLY_LINKED_LIST_SINGLY_LINKED_LIST_H_
#define LIB_SINGLY_LINKED_LIST_SINGLY_LINKED_LIST_H_

#include <cstddef>
#include <stdexcept>

template <typename T>
class SinglyLinkedList {
  public:
    struct Node {
        T data;
        Node* next;

        explicit Node(const T& data_val, Node* next_ptr = nullptr);
        Node(const Node&) = default;
        Node(Node&&) = default;

        ~Node() = default;
    };

    template <typename Type>
    class Iterator {
          public:
        explicit Iterator(Type* cur = nullptr) : cur_(cur) {}
        Iterator(const Iterator&) = default;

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
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        Iterator& operator+=(int val) {
            if (val < 0) {
                throw std::invalid_argument("+= argument can't be negative");
            }

            while (val > 0) {
                if (cur_ == nullptr) {
                    throw std::out_of_range("Iterator out of range");
                }

                cur_ = cur_->next;
                --val;
            }

            return *this;
        }

        Iterator operator+(int val) const {
            Iterator temp = *this;
            temp += val;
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
    };

    using List = SinglyLinkedList;
    using iterator = Iterator<Node>;
    using const_iterator = Iterator<const Node>;

    iterator begin() noexcept { return iterator(head_); }
    iterator end() noexcept { return iterator(nullptr); }

    const_iterator begin() const noexcept { return const_iterator(head_); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }

    SinglyLinkedList();
    SinglyLinkedList(const SinglyLinkedList& other);
    SinglyLinkedList(SinglyLinkedList&& other) noexcept;

    ~SinglyLinkedList();

    List& operator=(const List& other);
    List& operator=(List&& other) noexcept;

    void push_front(const T& element);
    void push_back(const T& element);
    Node* insert(const T& element, size_t index);
    Node* insert(const T& element, Node* pos);

    T pop_front();
    T pop_back();
    T erase(size_t index);
    T erase(Node* pos);

    Node* find(const T& element) const noexcept;

    size_t size() const noexcept;
    bool is_empty() const noexcept;

    T& top() const;

  private:
    void clear() noexcept;

    Node* head_;
    Node* tail_;
    size_t size_;
};

template <typename T>
SinglyLinkedList<T>::Node::Node(const T& data_val, Node* next_ptr)
    : data(data_val), next(next_ptr) {
}

template <typename T>
SinglyLinkedList<T>::SinglyLinkedList()
    : head_(nullptr), tail_(nullptr), size_(0) {
}

template <typename T>
SinglyLinkedList<T>::SinglyLinkedList(const SinglyLinkedList& other) {
    if (!other.head_) {
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
        return;
    }

    head_ = new Node(other.head_->data);

    Node* current_this = head_;
    Node* current_other = other.head_->next;

    while (current_other != nullptr) {
        current_this->next = new Node(current_other->data);
        current_this = current_this->next;
        current_other = current_other->next;
    }

    tail_ = current_this;
    size_ = other.size_;
}

template <typename T>
SinglyLinkedList<T>::SinglyLinkedList(SinglyLinkedList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

template <typename T>
SinglyLinkedList<T>::~SinglyLinkedList() { clear(); }

template <typename T>
auto SinglyLinkedList<T>::operator=(const List& other) -> List& {
    if (this == &other) {
        return *this;
    }

    clear();

    if (!other.head_) {
        head_ = nullptr;
        tail_ = nullptr;
        size_ = 0;
        return *this;
    }

    head_ = new Node(other.head_->data);

    Node* current_this = head_;
    Node* current_other = other.head_->next;

    while (current_other != nullptr) {
        current_this->next = new Node(current_other->data);
        current_this = current_this->next;
        current_other = current_other->next;
    }

    tail_ = current_this;
    size_ = other.size_;

    return *this;
}

template <typename T>
auto SinglyLinkedList<T>::operator=(List&& other) noexcept -> List& {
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

template <typename T>
void SinglyLinkedList<T>::push_front(const T& element) {
    Node* new_node = new Node(element, head_);

    if (is_empty()) {
        tail_ = new_node;
    }

    head_ = new_node;
    ++size_;
}

template <typename T>
void SinglyLinkedList<T>::push_back(const T& element) {
    Node* new_node = new Node(element);

    if (is_empty()) {
        head_ = new_node;
        tail_ = new_node;
        ++size_;
        return;
    }

    tail_->next = new_node;
    tail_ = new_node;

    ++size_;
}

template <typename T>
auto SinglyLinkedList<T>::insert(const T& element, size_t index) -> Node* {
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

    Node* current_element = head_;
    for (size_t i = 0; i < index - 1; ++i) {
        current_element = current_element->next;
    }

    Node* new_node = new Node(element, current_element->next);
    current_element->next = new_node;

    ++size_;
    return new_node;
}

template <typename T>
auto SinglyLinkedList<T>::insert(const T& element, Node* pos) -> Node* {
    if (pos == nullptr) {
        throw std::invalid_argument("Can't insert before nullptr");
    }
    if (pos == head_) {
        push_front(element);
        return head_;
    }

    Node* current_element = head_;
    while (current_element != nullptr && current_element->next != pos) {
        current_element = current_element->next;
    }
    if (current_element == nullptr) {
        throw std::invalid_argument("Invalid pos to insert");
    }

    Node* new_node = new Node(element, pos);
    current_element->next = new_node;

    ++size_;
    return new_node;
}

template <typename T>
T SinglyLinkedList<T>::pop_front() {
    if (is_empty()) {
        throw std::underflow_error("Can't pop in empty list");
    }

    Node* old_head = head_;
    T popped = old_head->data;

    head_ = head_->next;
    delete old_head;

    if (size_ == 1) {
        tail_ = nullptr;
    }

    --size_;
    return popped;
}

template <typename T>
T SinglyLinkedList<T>::pop_back() {
    if (is_empty()) {
        throw std::underflow_error("Can't pop in empty list");
    }

    T popped = tail_->data;

    if (size_ == 1) {
        delete head_;
        head_ = nullptr;
        tail_ = nullptr;
        --size_;
        return popped;
    }

    Node* current_element = head_;
    while (current_element->next != tail_) {
        current_element = current_element->next;
    }

    tail_ = current_element;
    delete current_element->next;
    current_element->next = nullptr;

    --size_;
    return popped;
}

template <typename T>
T SinglyLinkedList<T>::erase(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index is out of range");
    }
    if (index == 0) {
        return pop_front();
    }
    if (index == size_ - 1) {
        return pop_back();
    }

    Node* current_element = head_;
    for (size_t i = 0; i < index - 1; ++i) {
        current_element = current_element->next;
    }

    Node* to_pop = current_element->next;
    T popped = to_pop->data;

    current_element->next = to_pop->next;
    delete to_pop;

    --size_;
    return popped;
}

template <typename T>
T SinglyLinkedList<T>::erase(Node* pos) {
    if (pos == nullptr) {
        throw std::invalid_argument("Can't erase nullptr");
    }
    if (pos == head_) {
        return pop_front();
    }
    if (pos == tail_) {
        return pop_back();
    }

    Node* current_element = head_;
    while (current_element != nullptr && current_element->next != pos) {
        current_element = current_element->next;
    }
    if (current_element == nullptr) {
        throw std::invalid_argument("Invalid pos to erase");
    }

    T popped = pos->data;
    current_element->next = pos->next;

    delete pos;

    --size_;
    return popped;
}

template <typename T>
auto SinglyLinkedList<T>::find(const T& element) const noexcept -> Node* {
    Node* current = head_;

    while (current != nullptr) {
        if (current->data == element) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

template <typename T>
size_t SinglyLinkedList<T>::size() const noexcept {
    return size_;
}

template <typename T>
bool SinglyLinkedList<T>::is_empty() const noexcept {
    return size_ == 0;
}

template <typename T>
T& SinglyLinkedList<T>::top() const {
    if (is_empty()) {
        throw std::underflow_error("Can't get top in empty list");
    }

    return head_->data;
}

template <typename T>
void SinglyLinkedList<T>::clear() noexcept {
    Node* current = head_;
    Node* to_delete = nullptr;

    while (current != nullptr) {
        to_delete = current;
        current = current->next;
        delete to_delete;
    }

    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

#endif  // LIB_SINGLY_LINKED_LIST_SINGLY_LINKED_LIST_H_
