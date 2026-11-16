#pragma once

#include <cstddef>

#include "Transport.h"

class TransportCollection {
public:
    TransportCollection();
    TransportCollection(const TransportCollection& other);
    TransportCollection(TransportCollection&& other) noexcept;
    TransportCollection& operator=(const TransportCollection& other);
    TransportCollection& operator=(TransportCollection&& other) noexcept;
    ~TransportCollection();

    void add(Transport* item);
    void removeAt(std::size_t index);
    void clear();

    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    Transport* operator[](std::size_t index);
    const Transport* operator[](std::size_t index) const;

    double totalMetric() const;

    void swap(TransportCollection& other) noexcept;

private:
    Transport** data_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t minCapacity);
};
