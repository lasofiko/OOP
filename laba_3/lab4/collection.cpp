#include "collection.h"
#include <stdexcept>

collect::collect(): data_(nullptr), size_(0), capacity_(0)
{
}

collect::~collect()
{
    for (std::size_t i = 0; i < size_; ++i)
        delete data_[i];

    delete[] data_;
}

std::size_t collect::size() const
{
    return size_;
}

Electric& collect::at(std::size_t index)
{
    if (index >= size_)
        throw std::out_of_range("Invalid index");

    return *data_[index];
}

const Electric& collect::at(std::size_t index) const
{
    if (index >= size_)
        throw std::out_of_range("Invalid index");

    return *data_[index];
}

double collect::totalMetric() const
{
    double total = 0.0;
    for (std::size_t i=0;i<size_;++i)
        total+=data_[i]->metric();

    return total;
}

void collect::add(Electric* obj)
{
    if (obj == nullptr)
        throw std::invalid_argument("Null component");

    for (std::size_t i = 0; i < size_; ++i)
    {
        if (data_[i] == obj)
            throw std::invalid_argument("Duplicate component");
    }

    if (size_ == capacity_)
    {
        const std::size_t newCapacity = capacity_ == 0 ? 2 : capacity_ * 2;

        Electric** newData = new Electric*[newCapacity];

        for (std::size_t i = 0; i < size_; ++i)
            newData[i] = data_[i];

        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    data_[size_] = obj;
    ++size_;
}

void collect::remove(std::size_t index)
{
    if (index >= size_)
        throw std::out_of_range("Invalid index");

    delete data_[index];

    for (std::size_t i = index; i + 1 < size_; ++i)
        data_[i] = data_[i + 1];

    --size_;
    data_[size_] = nullptr;
}

collect::collect(collect&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
{
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

collect& collect::operator=(collect&& other) noexcept
{
    if (this == &other)
        return *this;

    for (std::size_t i = 0; i < size_; ++i)
        delete data_[i];

    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return *this;
}