
#include "tree.h"
#include <utility>
#include <algorithm>

struct tree::node
{
    std::shared_ptr<route> data;
    std::unique_ptr<node> lf;
    std::unique_ptr<node> rg;

    explicit node(const route& r)
        : data(std::make_shared<route>(r)), lf(nullptr), rg(nullptr)
    {
    }
};

tree::tree()
    : root_(nullptr), size_(0)
{
}

tree::~tree() = default;

tree::tree(tree&& other) noexcept
    : root_(std::move(other.root_)), size_(other.size_)
{
    other.size_ = 0;
}

tree& tree::operator=(tree&& other) noexcept
{
    if (this != &other)
    {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }

    return *this;
}

bool tree::insert_node(std::unique_ptr<node>& current, const route& r)
{
    if (!current)
    {
        current = std::make_unique<node>(r);
        return true;
    }

    if (r < *current->data)
        return insert_node(current->lf, r);

    if (*current->data < r)
        return insert_node(current->rg, r);

    return false;
}

bool tree::insert(const route& r)
{
    bool result = insert_node(root_, r);

    if (result)
        ++size_;

    return result;
}

std::weak_ptr<const route> tree::find(const route& r) const
{
    const node* current = root_.get();

    while (current)
    {
        if (r < *current->data)
            current = current->lf.get();

        else if (*current->data < r)
            current = current->rg.get();

        else
            return current->data;
    }

    return {};
}

std::size_t tree::size() const
{
    return size_;
}

bool tree::empty() const
{
    return size_ == 0;
}

std::size_t tree::height_node(const node* current) const
{
    if (!current)
        return 0;

    return 1 + std::max(
        height_node(current->lf.get()),
        height_node(current->rg.get())
    );
}

std::size_t tree::height() const
{
    return height_node(root_.get());
}

bool tree::remove(const route& r)
{
    bool result = remove_node(root_, r);

    if (result)
        --size_;

    return result;
}

bool tree::remove_node(std::unique_ptr<node>& current,
                       const route& r)
{
    if (!current)
        return false;

    if (r < *current->data)
        return remove_node(current->lf, r);

    if (*current->data < r)
        return remove_node(current->rg, r);

    if (!current->lf && !current->rg)
    {
        current.reset();
    }
    else if (!current->lf)
    {
        auto child = std::move(current->rg);
        current = std::move(child);
    }
    else if (!current->rg)
    {
        auto child = std::move(current->lf);
        current = std::move(child);
    }
    else
    {
        auto* successor = &current->rg;

        while ((*successor)->lf)
            successor = &((*successor)->lf);

        current->data = std::move((*successor)->data);

        auto child = std::move((*successor)->rg);
        *successor = std::move(child);
    }

    return true;
}

void tree::collect(const node* current,
                   const criterion* cr,
                   selection& result,
                   bool reverse) const
{
    if (!current)
        return;

    if (reverse)
        collect(current->rg.get(), cr, result, reverse);
    else
        collect(current->lf.get(), cr, result, reverse);

    if (!cr || cr->matches(*current->data))
        result.push_back(current->data);

    if (reverse)
        collect(current->lf.get(), cr, result, reverse);
    else
        collect(current->rg.get(), cr, result, reverse);
}
selection tree::inorder() const
{
    selection result;

    collect(root_.get(), nullptr, result, false);

    return result;
}
selection tree::reverse_order() const
{
    selection result;

    collect(root_.get(), nullptr, result, true);

    return result;
}
selection tree::select(const criterion& cr) const
{
    selection result;

    collect(root_.get(), &cr, result, false);

    return result;
}