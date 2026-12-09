#pragma once

class order
{
    int product_id_;
    int client_id_;
    int quantity_;

public:
    order(int product_id, int client_id, int quantity);
    virtual ~order() = default;

    int getProductId() const;
    int getClientId() const;
    int getQuantity() const;
    long long totalPrice(int price) const;

    virtual const char* getType() const = 0;
    virtual int deliveryPrice() const = 0;
};

class online_order final : public order
{
public:
    using order::order;
    const char* getType() const override;
    int deliveryPrice() const override;
};

class offline_order final : public order
{
public:
    using order::order;
    const char* getType() const override;
    int deliveryPrice() const override;
};
