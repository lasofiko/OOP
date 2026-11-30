#pragma once

#include <memory>
#include <cstddef>
#include "route.h"
#include "criterion.h"
#include "selection.h"

class tree
{
    struct node;
    std::unique_ptr<node> root_;
    std::size_t size_;

    public:
        tree();
        virtual ~tree();
        tree(const tree& other) = delete;
        tree& operator=(const tree& other) = delete;
        tree(tree&& other) noexcept;
        tree& operator=(tree&& other) noexcept;
        bool remove(const route& r);
        selection inorder() const;
        selection reverse_order() const;
        selection select(const criterion& cr) const;

        bool insert(const route& r);
        std::weak_ptr<const route> find(const route& r) const;
        std::size_t size() const;
        std::size_t height() const;
        bool empty() const;

    private:
        bool insert_node(std::unique_ptr<node>& current, const route& r);
        std::size_t height_node(const node* current) const;    
        bool remove_node(std::unique_ptr<node>& current, const route& r);

        void collect(const node* current, const criterion* cr, selection& result, bool reverse) const;
};