#pragma once

#include "criterion.h"
#include <cstddef>
#include <map>
#include <memory>
#include <vector>

struct client
{
    std::string name;
};

class shop
{
    std::map<int, product> products_;
    std::map<int, client> clients_;
    std::map<int, std::unique_ptr<order>> orders_;

    friend class shop_commands;
    friend class shop_queries;
};

class shop_commands
{
    shop& data_;

    void checkOrder(const std::unique_ptr<order>& o) const;

public:
    explicit shop_commands(shop& data);

    void addProduct(int id, product p);
    void editProduct(int id, product p);
    void removeProduct(int id);

    void addClient(int id, client c);
    void editClient(int id, client c);
    void removeClient(int id);

    void addOrder(int id, std::unique_ptr<order> o);
    void editOrder(int id, std::unique_ptr<order> o);
    void removeOrder(int id);
    std::size_t removeMatching(const criterion& cr);
};

class shop_queries
{
    const shop& data_;

public:
    explicit shop_queries(const shop& data);

    const product& getProduct(int id) const;
    const client& getClient(int id) const;
    const order& getOrder(int id) const;

    const std::map<int, product>& products() const;
    const std::map<int, client>& clients() const;

    long long orderPrice(int id) const;
    std::vector<int> select(const criterion& cr) const;
    std::size_t count(const criterion& cr) const;
    double total(const criterion& cr) const;
    double average(const criterion& cr) const;
    std::vector<int> top(std::size_t n) const;
};
