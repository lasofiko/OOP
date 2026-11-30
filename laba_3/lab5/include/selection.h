#pragma once

#include <memory>
#include <cstddef>
#include "route.h"

class selection
{
    std::unique_ptr<std::weak_ptr<const route>[]> data_;
    std::size_t size_;
    std::size_t capacity_;

    public:
        selection();
        virtual ~selection() = default;
        selection(const selection& other);
        selection(selection&& other) noexcept;
        selection& operator=(const selection& other);
        selection& operator=(selection&& other) noexcept;

        std::size_t size() const;
        std::size_t capacity() const;
        bool empty() const;
        void push_back(std::weak_ptr<const route> r);
        std::weak_ptr<const route> operator[](std::size_t index) const;

    private:
        void resize();
    };