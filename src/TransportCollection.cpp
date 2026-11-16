#include "TransportCollection.h"

#include <stdexcept>
#include <utility>

static const std::size_t kInitialCapacity = 4;

TransportCollection::TransportCollection()
    : data_(nullptr), size_(0), capacity_(0) {}

TransportCollection::TransportCollection(const TransportCollection& other)
    : data_(nullptr), size_(0), capacity_(0) {
    if (other.size_ > 0) {
        data_ = new Transport*[other.size_];
        for (std::size_t i = 0; i < other.size_; ++i) {
            data_[i] = other.data_[i]->clone();
        }
        size_ = other.size_;
        capacity_ = other.size_;
    }
}

TransportCollection::TransportCollection(TransportCollection&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

TransportCollection& TransportCollection::operator=(const TransportCollection& other) {
    if (this != &other) {
        TransportCollection tmp(other);
        swap(tmp);
    }
    return *this;
}

TransportCollection& TransportCollection::operator=(TransportCollection&& other) noexcept {
    if (this != &other) {
        clear();
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

TransportCollection::~TransportCollection() {
    clear();
    delete[] data_;
}

void TransportCollection::swap(TransportCollection& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void TransportCollection::reserve(std::size_t minCapacity) {
    if (minCapacity <= capacity_) {
        return;
    }
    std::size_t newCapacity = (capacity_ == 0) ? kInitialCapacity : capacity_ * 2;
    while (newCapacity < minCapacity) {
        newCapacity *= 2;
    }

    Transport** newData = new Transport*[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }
    delete[] data_;
    data_ = newData;
    capacity_ = newCapacity;
}

void TransportCollection::add(Transport* item) {
    if (item == nullptr) {
        throw std::invalid_argument("Null pointer passed to TransportCollection::add");
    }
    reserve(size_ + 1);
    data_[size_] = item;
    ++size_;
}

void TransportCollection::removeAt(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    delete data_[index];
    for (std::size_t i = index; i + 1 < size_; ++i) {
        data_[i] = data_[i + 1];
    }
    --size_;
}

void TransportCollection::clear() {
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    size_ = 0;
}

Transport* TransportCollection::operator[](std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

const Transport* TransportCollection::operator[](std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

double TransportCollection::totalMetric() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
        sum += data_[i]->metric();
    }
    return sum;
}
