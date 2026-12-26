#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>

template <typename T>
class Stack {
private:
    T* data_;
    std::size_t size_;
    std::size_t capacity_;

    void increaseCapacity() {
        std::size_t newCapacity = (capacity_ == 0) ? 4 : capacity_ * 2;
        T* newData = new T[newCapacity];

        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }

        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    void swap(Stack& other) {
        T* tempData = data_;
        data_ = other.data_;
        other.data_ = tempData;

        std::size_t tempSize = size_;
        size_ = other.size_;
        other.size_ = tempSize;

        std::size_t tempCapacity = capacity_;
        capacity_ = other.capacity_;
        other.capacity_ = tempCapacity;
    }

public:
    Stack() : data_(nullptr), size_(0), capacity_(0) {}

    Stack(const Stack& other)
        : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (capacity_ != 0) {
            data_ = new T[capacity_];
            for (std::size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    ~Stack() {
        delete[] data_;
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            Stack copy(other);
            swap(copy);
        }
        return *this;
    }

    void push(const T& value) {
        if (size_ == capacity_) {
            increaseCapacity();
        }
        data_[size_] = value;
        ++size_;
    }

    T pop() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }

        T value = data_[size_ - 1];
        --size_;
        return value;
    }

    T& top() {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_[size_ - 1];
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("Stack is empty");
        }
        return data_[size_ - 1];
    }

    bool empty() const {
        return size_ == 0;
    }

    std::size_t size() const {
        return size_;
    }

    void clear() {
        size_ = 0;
    }

    Stack& operator<<(const T& value) {
        push(value);
        return *this;
    }


    Stack& operator>>(T& value) {
        value = pop();
        return *this;
    }


    T& operator[](std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Stack index is out of range");
        }
        return data_[index];
    }

    const T& operator[](std::size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Stack index is out of range");
        }
        return data_[index];
    }

    bool operator==(const Stack& other) const {
        if (size_ != other.size_) {
            return false;
        }

        for (std::size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) {
                return false;
            }
        }
        return true;
    }


    bool operator<(const Stack& other) const {
        std::size_t commonSize = (size_ < other.size_) ? size_ : other.size_;

        for (std::size_t i = 0; i < commonSize; ++i) {
            if (data_[i] < other.data_[i]) {
                return true;
            }
            if (other.data_[i] < data_[i]) {
                return false;
            }
        }

        return size_ < other.size_;
    }
};

#endif
