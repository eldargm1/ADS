#pragma once

#include <cstddef>
#include <stdexcept>

template <typename T>
class DLinkedList {
  using List = DLinkedList;

  struct Node {
    T _data;
    Node* _prev;
    Node* _next;

    explicit Node(const T& data, Node* prev = nullptr, Node* next = nullptr)
        : _data(data), _prev(prev), _next(next) {}
    Node(const Node&) = default;
    Node(Node&&) = default;
    ~Node() = default;
  };

  template <typename Type>
  class Iterator {
    Type* _cur;
    Node* _tail;

   public:
    explicit Iterator(Type* cur = nullptr, Node* tail = nullptr) noexcept
        : _cur(cur), _tail(tail) {}
    Iterator(const Iterator&) noexcept = default;

    auto& operator*() const {
      if (_cur == nullptr) {
        throw std::out_of_range("Null iterator");
      }
      return _cur->_data;
    }

    auto* operator->() const {
      if (_cur == nullptr) {
        throw std::out_of_range("Dereferencing null iterator");
      }
      return &(_cur->_data);
    }

    Iterator& operator=(const Iterator& other) noexcept {
      if (this == &other) {
        return *this;
      }
      _cur = other._cur;
      _tail = other._tail;
      return *this;
    }

    Iterator& operator++() {
      if (_cur == nullptr) {
        throw std::out_of_range("Iterator out of range");
      }
      _cur = _cur->_next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator temp(*this);
      ++(*this);
      return temp;
    }

    Iterator& operator--() {
      if (_cur == nullptr) {
        if (_tail == nullptr) {
          throw std::out_of_range("Iterator out of range");
        }
        _cur = _tail;
        return *this;
      }
      if (_cur->_prev == nullptr) {
        throw std::out_of_range("Iterator out of range");
      }
      _cur = _cur->_prev;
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
      return _cur == other._cur;
    }

    bool operator!=(const Iterator& other) const noexcept {
      return !(*this == other);
    }
  };

  Node* _head;
  Node* _tail;
  size_t _size;

 public:
  typedef Iterator<Node> iterator;
  typedef Iterator<const Node> const_iterator;

  iterator begin() noexcept {
    return iterator(_head, _tail);
  }

  iterator end() noexcept {
    return iterator(nullptr, _tail);
  }

  const_iterator begin() const noexcept {
    return const_iterator(_head, _tail);
  }

  const_iterator end() const noexcept {
    return const_iterator(nullptr, _tail);
  }

  DLinkedList() noexcept : _head(nullptr), _tail(nullptr), _size(0) {}

  DLinkedList(const DLinkedList& other)
      : _head(nullptr), _tail(nullptr), _size(0) {
    for (Node* cur = other._head; cur != nullptr; cur = cur->_next) {
      push_back(cur->_data);
    }
  }

  DLinkedList(DLinkedList&& other) noexcept
      : _head(other._head), _tail(other._tail), _size(other._size) {
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
  }

  ~DLinkedList() {
    clear();
  }

  List& operator=(const List& other) {
    if (this == &other) {
      return *this;
    }
    clear();
    for (Node* cur = other._head; cur != nullptr; cur = cur->_next) {
      push_back(cur->_data);
    }
    return *this;
  }

  List& operator=(List&& other) noexcept {
    if (this == &other) {
      return *this;
    }
    clear();
    _head = other._head;
    _tail = other._tail;
    _size = other._size;
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
    return *this;
  }

  void push_front(const T& element) {
    Node* new_node = new Node(element, nullptr, _head);
    if (_head != nullptr) {
      _head->_prev = new_node;
    } else {
      _tail = new_node;
    }
    _head = new_node;
    ++_size;
  }

  void push_back(const T& element) {
    Node* new_node = new Node(element, _tail, nullptr);
    if (_tail != nullptr) {
      _tail->_next = new_node;
    } else {
      _head = new_node;
    }
    _tail = new_node;
    ++_size;
  }

  Node* insert(const T& element, size_t index) {
    if (index > _size) {
      throw std::out_of_range("Index is out of range");
    }
    if (index == 0) {
      push_front(element);
      return _head;
    }
    if (index == _size) {
      push_back(element);
      return _tail;
    }

    Node* cur = _head;
    for (size_t i = 0; i < index; ++i) {
      cur = cur->_next;
    }
    Node* new_node = new Node(element, cur->_prev, cur);
    cur->_prev->_next = new_node;
    cur->_prev = new_node;
    ++_size;
    return new_node;
  }

  T pop_front() {
    if (is_empty()) {
      throw std::underflow_error("Can't pop in empty list");
    }
    Node* old_head = _head;
    T popped = old_head->_data;
    _head = _head->_next;
    if (_head != nullptr) {
      _head->_prev = nullptr;
    } else {
      _tail = nullptr;
    }
    delete old_head;
    --_size;
    return popped;
  }

  T pop_back() {
    if (is_empty()) {
      throw std::underflow_error("Can't pop in empty list");
    }
    Node* old_tail = _tail;
    T popped = old_tail->_data;
    _tail = _tail->_prev;
    if (_tail != nullptr) {
      _tail->_next = nullptr;
    } else {
      _head = nullptr;
    }
    delete old_tail;
    --_size;
    return popped;
  }

  T erase(size_t index) {
    if (index >= _size) {
      throw std::out_of_range("Index is out of range");
    }
    if (index == 0) {
      return pop_front();
    }
    if (index == _size - 1) {
      return pop_back();
    }

    Node* cur = _head;
    for (size_t i = 0; i < index; ++i) {
      cur = cur->_next;
    }
    T popped = cur->_data;
    cur->_prev->_next = cur->_next;
    cur->_next->_prev = cur->_prev;
    delete cur;
    --_size;
    return popped;
  }

  Node* find(const T& element) const noexcept {
    for (Node* cur = _head; cur != nullptr; cur = cur->_next) {
      if (cur->_data == element) {
        return cur;
      }
    }
    return nullptr;
  }

  inline size_t size() const noexcept {
    return _size;
  }

  inline bool is_empty() const noexcept {
    return _size == 0;
  }

  inline T& front() const {
    if (is_empty()) {
      throw std::underflow_error("Can't get front in empty list");
    }
    return _head->_data;
  }

  inline T& back() const {
    if (is_empty()) {
      throw std::underflow_error("Can't get back in empty list");
    }
    return _tail->_data;
  }

 private:
  void clear() noexcept {
    Node* cur = _head;
    while (cur != nullptr) {
      Node* next = cur->_next;
      delete cur;
      cur = next;
    }
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
  }
};
