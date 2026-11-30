#pragma once
#include "Electric.h"
#include <cstddef>
class collect
{
    
    private:
        Electric** data_;
        std::size_t size_;
        std::size_t capacity_;
    public:

        collect();
        ~collect();

        collect(const collect& other);
        collect& operator=(const collect& other);

        collect(collect&& other) noexcept;
        collect& operator=(collect&& other) noexcept;    

        void add(Electric* object);
        void remove(std::size_t index);

        std::size_t size() const;
        double totalMetric() const;

        Electric& at(std::size_t index);
        const Electric& at(std::size_t index) const;
};