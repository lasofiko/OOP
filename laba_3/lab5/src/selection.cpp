#include "selection.h"
#include <utility>
#include <stdexcept>

selection::selection()
    : data_(nullptr), size_(0), capacity_(0)
{
}
std::size_t selection::size() const
{
    return size_;
}
std::size_t selection::capacity() const
{
    return capacity_;
}
bool selection::empty() const
{
    return (size_)==0;
}
std::weak_ptr<const route> selection::operator[](std::size_t index) const
{
    if(index>=size_)
        throw std::out_of_range("Invalid index");

    return data_[index];
}
void selection::resize()
{
    std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    auto new_data =
    std::make_unique<std::weak_ptr<const route>[]>(new_capacity);
    for (std::size_t i = 0; i < size_; ++i)
        new_data[i] = std::move(data_[i]);
    
    data_ = std::move(new_data);    
    capacity_ = new_capacity;

}
void selection::push_back(std::weak_ptr<const route> r)
{
    if (size_ == capacity_)
        resize();

    data_[size_] = std::move(r);

    ++size_;
}

selection::selection(const selection& other)
    : data_(nullptr),size_(other.size_), capacity_(other.capacity_)
{
    if (capacity_ > 0)
    {
        data_ = std::make_unique<
            std::weak_ptr<const route>[]>(capacity_);

        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = other.data_[i];
        }
    }
}

selection::selection(selection&& other) noexcept
    : data_ (std::move(other.data_)), size_(other.size_), capacity_(other.capacity_)
{
    other.size_ = 0;
    other.capacity_ = 0;
}

selection& selection::operator=(const selection& other)
{
    if (this != &other)
    {
        selection temp(other);

        *this = std::move(temp);
    }

    return *this;
}

selection& selection::operator=(selection&& other) noexcept
{
    if (this != &other)
    {
        data_ = std::move(other.data_);
        size_=other.size_;
        capacity_=other.capacity_;
        other.size_=0;
        other.capacity_=0;
    }

    return *this;
}