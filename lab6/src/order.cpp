#include "order.h"
#include <stdexcept>

order::order(int product_id, int client_id, int quantity)
    : product_id_(product_id), client_id_(client_id), quantity_(quantity)
{
    if (product_id <= 0 || client_id <= 0 || quantity <= 0)
        throw std::invalid_argument("IDs and quantity must be positive");
}

int order::getProductId() const
{
    return product_id_;
}

int order::getClientId() const
{
    return client_id_;
}

int order::getQuantity() const
{
    return quantity_;
}

long long order::totalPrice(int price) const
{
    return 1LL * price * quantity_ + deliveryPrice();
}

const char* online_order::getType() const
{
    return "Online";
}

int online_order::deliveryPrice() const
{
    return 300;
}

const char* offline_order::getType() const
{
    return "Offline";
}

int offline_order::deliveryPrice() const
{
    return 0;
}
