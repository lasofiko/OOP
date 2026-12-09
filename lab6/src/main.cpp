#include "shop.h"
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

std::string readText(const char* prompt)
{
    std::cout << prompt;
    std::string text;
    if (!std::getline(std::cin, text))
        throw std::runtime_error("Input ended");

    std::size_t first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos)
        throw std::invalid_argument("Enter a value");

    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

template<class T = int>
T readNumber(const char* prompt)
{
    std::istringstream input(readText(prompt));
    T value;
    if (!(input >> value))
        throw std::invalid_argument("Enter a whole number");

    input >> std::ws;
    if (!input.eof())
        throw std::invalid_argument("Enter a whole number");

    return value;
}

using order_factory = std::unique_ptr<order> (*)(int, int, int);
using criterion_factory = std::unique_ptr<criterion> (*)();

template<class T>
std::unique_ptr<order> makeOrder(int product_id, int client_id, int quantity)
{
    return std::make_unique<T>(product_id, client_id, quantity);
}

template<class Factory>
Factory choose(const std::vector<std::pair<const char*, Factory>>& options)
{
    for (std::size_t i = 0; i < options.size(); ++i)
        std::cout << i + 1 << ". " << options[i].first << '\n';

    int number = readNumber("Choose: ");
    if (number < 1 || static_cast<std::size_t>(number) > options.size())
        throw std::invalid_argument("Unknown option");

    return options[number - 1].second;
}

void printProduct(int id, const product& p)
{
    std::cout << id << ". " << p.name << " | " << p.category
              << " | " << p.price << " RUB\n";
}

void printClient(int id, const client& c)
{
    std::cout << id << ". " << c.name << '\n';
}

void printOrder(int id, const shop_queries& queries)
{
    const order& o = queries.getOrder(id);
    const product& p = queries.getProduct(o.getProductId());
    const client& c = queries.getClient(o.getClientId());

    std::cout << id << ". " << o.getType() << " | " << c.name
              << " | " << p.name << " x " << o.getQuantity()
              << " | " << queries.orderPrice(id) << " RUB\n";
}

void printOrders(const std::vector<int>& ids, const shop_queries& queries)
{
    if (ids.empty())
        std::cout << "No orders\n";

    for (int id : ids)
        printOrder(id, queries);
}

int recordAction()
{
    std::cout << "\n1. Add\n2. Find by ID\n3. Edit\n4. Delete\n5. List all\n0. Back\n";
    int action = readNumber("Choose: ");
    if (action < 0 || action > 5)
        throw std::invalid_argument("Unknown option");

    return action;
}

void productMenu(shop_commands& commands, const shop_queries& queries)
{
    int action = recordAction();
    if (action == 0)
        return;

    if (action == 5)
    {
        for (const auto& [id, p] : queries.products())
            printProduct(id, p);
        return;
    }

    int id = readNumber("Product ID: ");
    if (action == 2)
        printProduct(id, queries.getProduct(id));
    else if (action == 4)
        commands.removeProduct(id);
    else
    {
        product p{readText("Name: "), readText("Category: "), readNumber("Price (RUB): ")};
        if (action == 1)
            commands.addProduct(id, std::move(p));
        else
            commands.editProduct(id, std::move(p));
    }
}

void clientMenu(shop_commands& commands, const shop_queries& queries)
{
    int action = recordAction();
    if (action == 0)
        return;

    if (action == 5)
    {
        for (const auto& [id, c] : queries.clients())
            printClient(id, c);
        return;
    }

    int id = readNumber("Client ID: ");
    if (action == 2)
        printClient(id, queries.getClient(id));
    else if (action == 4)
        commands.removeClient(id);
    else
    {
        client c{readText("Name: ")};
        if (action == 1)
            commands.addClient(id, std::move(c));
        else
            commands.editClient(id, std::move(c));
    }
}

void orderMenu(shop_commands& commands, const shop_queries& queries,
               const std::vector<std::pair<const char*, order_factory>>& types)
{
    int action = recordAction();
    if (action == 0)
        return;

    if (action == 5)
    {
        printOrders(queries.select(all_criterion()), queries);
        return;
    }

    int id = readNumber("Order ID: ");
    if (action == 2)
        printOrder(id, queries);
    else if (action == 4)
        commands.removeOrder(id);
    else
    {
        int product_id = readNumber("Product ID: ");
        int client_id = readNumber("Client ID: ");
        int quantity = readNumber("Quantity: ");
        auto o = choose(types)(product_id, client_id, quantity);

        if (action == 1)
            commands.addOrder(id, std::move(o));
        else
            commands.editOrder(id, std::move(o));
    }
}

int main()
{
    shop data;
    shop_commands commands(data);
    shop_queries queries(data);

    const std::vector<std::pair<const char*, order_factory>> types = {
        {"Online", makeOrder<online_order>},
        {"Offline", makeOrder<offline_order>}
    };

    const std::vector<std::pair<const char*, criterion_factory>> criteria = {
        {"Maximum price", []() -> std::unique_ptr<criterion>
            { return std::make_unique<price_criterion>(readNumber<long long>("Maximum (RUB): ")); }},
        {"Product category", []() -> std::unique_ptr<criterion>
            { return std::make_unique<category_criterion>(readText("Category: ")); }},
        {"All orders", []() -> std::unique_ptr<criterion>
            { return std::make_unique<all_criterion>(); }}
    };

    while (true)
    {
        try
        {
            std::cout << "\n1. Products\n2. Clients\n3. Orders\n"
                      << "4. Select orders\n5. Count orders\n6. Total and average\n"
                      << "7. Top orders by price\n8. Delete orders by criterion\n0. Exit\n";

            int action = readNumber("Choose: ");
            switch (action)
            {
                case 0:
                    return 0;
                case 1:
                    productMenu(commands, queries);
                    break;
                case 2:
                    clientMenu(commands, queries);
                    break;
                case 3:
                    orderMenu(commands, queries, types);
                    break;
                case 4:
                {
                    auto cr = choose(criteria)();
                    printOrders(queries.select(*cr), queries);
                    break;
                }
                case 5:
                {
                    auto cr = choose(criteria)();
                    std::cout << "Count: " << queries.count(*cr) << '\n';
                    break;
                }
                case 6:
                {
                    auto cr = choose(criteria)();
                    std::cout << std::fixed << std::setprecision(2)
                              << "Total: " << queries.total(*cr) << " RUB\n"
                              << "Average: " << queries.average(*cr) << " RUB\n";
                    break;
                }
                case 7:
                {
                    int n = readNumber("Number of orders: ");
                    if (n < 0)
                        throw std::invalid_argument("Number cannot be negative");
                    printOrders(queries.top(n), queries);
                    break;
                }
                case 8:
                {
                    auto cr = choose(criteria)();
                    std::cout << "Deleted: " << commands.removeMatching(*cr) << '\n';
                    break;
                }
                default:
                    throw std::invalid_argument("Unknown option");
            }
        }
        catch (const std::exception& e)
        {
            if (!std::cin)
                return 0;

            std::cout << "Error: " << e.what() << '\n';
        }
    }
}
