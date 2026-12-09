#include "shop.h"
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <utility>

namespace
{
    void checkProduct(const product& p)
    {
        if (p.name.empty() || p.category.empty() || p.price < 0)
            throw std::invalid_argument("Enter a name, a category and a nonnegative price");
    }

    void checkClient(const client& c)
    {
        if (c.name.empty())
            throw std::invalid_argument("Client name cannot be empty");
    }

    void checkId(int id)
    {
        if (id <= 0)
            throw std::invalid_argument("ID must be positive");
    }

    double sumPrices(const shop_queries& queries, const std::vector<int>& ids)
    {
        return std::accumulate(ids.begin(), ids.end(), 0.0,
                               [&queries](double sum, int id)
        {
            return sum + queries.orderPrice(id);
        });
    }
}

shop_commands::shop_commands(shop& data) : data_(data)
{
}

void shop_commands::addProduct(int id, product p)
{
    checkId(id);
    checkProduct(p);
    if (!data_.products_.emplace(id, std::move(p)).second)
        throw std::invalid_argument("Product ID already exists");
}

void shop_commands::editProduct(int id, product p)
{
    checkProduct(p);
    data_.products_.at(id) = std::move(p);
}

void shop_commands::removeProduct(int id)
{
    bool used = std::any_of(data_.orders_.begin(), data_.orders_.end(),
                            [id](const auto& entry)
    {
        return entry.second->getProductId() == id;
    });

    if (used)
        throw std::logic_error("The product is used in an order");
    if (data_.products_.erase(id) == 0)
        throw std::out_of_range("Product not found");
}

void shop_commands::addClient(int id, client c)
{
    checkId(id);
    checkClient(c);
    if (!data_.clients_.emplace(id, std::move(c)).second)
        throw std::invalid_argument("Client ID already exists");
}

void shop_commands::editClient(int id, client c)
{
    checkClient(c);
    data_.clients_.at(id) = std::move(c);
}

void shop_commands::removeClient(int id)
{
    bool used = std::any_of(data_.orders_.begin(), data_.orders_.end(),
                            [id](const auto& entry)
    {
        return entry.second->getClientId() == id;
    });

    if (used)
        throw std::logic_error("The client is used in an order");
    if (data_.clients_.erase(id) == 0)
        throw std::out_of_range("Client not found");
}

void shop_commands::checkOrder(const std::unique_ptr<order>& o) const
{
    if (!o)
        throw std::invalid_argument("Order is empty");
    if (!data_.products_.contains(o->getProductId()))
        throw std::out_of_range("Product not found");
    if (!data_.clients_.contains(o->getClientId()))
        throw std::out_of_range("Client not found");
}

void shop_commands::addOrder(int id, std::unique_ptr<order> o)
{
    checkId(id);
    checkOrder(o);
    if (!data_.orders_.emplace(id, std::move(o)).second)
        throw std::invalid_argument("Order ID already exists");
}

void shop_commands::editOrder(int id, std::unique_ptr<order> o)
{
    checkOrder(o);
    data_.orders_.at(id) = std::move(o);
}

void shop_commands::removeOrder(int id)
{
    if (data_.orders_.erase(id) == 0)
        throw std::out_of_range("Order not found");
}

std::size_t shop_commands::removeMatching(const criterion& cr)
{
    std::vector<int> ids = shop_queries(data_).select(cr);

    for (int id : ids)
        data_.orders_.erase(id);

    return ids.size();
}

shop_queries::shop_queries(const shop& data) : data_(data)
{
}

const product& shop_queries::getProduct(int id) const
{
    return data_.products_.at(id);
}

const client& shop_queries::getClient(int id) const
{
    return data_.clients_.at(id);
}

const order& shop_queries::getOrder(int id) const
{
    return *data_.orders_.at(id);
}

const std::map<int, product>& shop_queries::products() const
{
    return data_.products_;
}

const std::map<int, client>& shop_queries::clients() const
{
    return data_.clients_;
}

long long shop_queries::orderPrice(int id) const
{
    const order& o = getOrder(id);
    return o.totalPrice(getProduct(o.getProductId()).price);
}

std::vector<int> shop_queries::select(const criterion& cr) const
{
    std::vector<int> result;

    for (const auto& [id, o] : data_.orders_)
    {
        if (cr.matches(*o, getProduct(o->getProductId())))
            result.push_back(id);
    }

    return result;
}

std::size_t shop_queries::count(const criterion& cr) const
{
    return select(cr).size();
}

double shop_queries::total(const criterion& cr) const
{
    return sumPrices(*this, select(cr));
}

double shop_queries::average(const criterion& cr) const
{
    std::vector<int> ids = select(cr);
    if (ids.empty())
        return 0;

    return sumPrices(*this, ids) / ids.size();
}

std::vector<int> shop_queries::top(std::size_t n) const
{
    std::vector<int> ids = select(all_criterion());

    std::stable_sort(ids.begin(), ids.end(), [this](int first, int second)
    {
        return orderPrice(first) > orderPrice(second);
    });

    if (n < ids.size())
        ids.resize(n);

    return ids;
}
