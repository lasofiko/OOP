#include "shop.h"
#include <gtest/gtest.h>
#include <stdexcept>

class ShopTest : public testing::Test
{
protected:
    shop data;
    shop_commands commands{data};
    shop_queries queries{data};

    void SetUp() override
    {
        commands.addProduct(1, {"Notebook", "Stationery", 100});
        commands.addProduct(2, {"Mug", "Kitchen", 500});
        commands.addClient(1, {"Anna"});
        commands.addClient(2, {"Ivan"});
        commands.addOrder(1, std::make_unique<online_order>(1, 1, 2));
        commands.addOrder(2, std::make_unique<offline_order>(2, 1, 1));
        commands.addOrder(3, std::make_unique<offline_order>(1, 2, 1));
    }
};

TEST_F(ShopTest, FindProductAndClient)
{
    EXPECT_EQ(queries.getProduct(1).name, "Notebook");
    EXPECT_EQ(queries.getClient(2).name, "Ivan");
}

TEST_F(ShopTest, MissingOrderThrows)
{
    EXPECT_THROW(queries.getOrder(10), std::out_of_range);
}

TEST_F(ShopTest, DuplicateProductKeepsOldValue)
{
    product replacement{"Pen", "Stationery", 30};
    EXPECT_THROW(commands.addProduct(1, replacement), std::invalid_argument);
    EXPECT_EQ(queries.getProduct(1).price, 100);
}

TEST_F(ShopTest, InvalidProductEditKeepsOldValue)
{
    product replacement{"Notebook", "Stationery", -1};
    EXPECT_THROW(commands.editProduct(1, replacement), std::invalid_argument);
    EXPECT_EQ(queries.getProduct(1).price, 100);
}

TEST_F(ShopTest, ProductEditUpdatesSearchAndOrderPrice)
{
    commands.editProduct(1, {"Notebook", "Office", 150});
    EXPECT_EQ(queries.select(category_criterion("Office")), (std::vector<int>{1, 3}));
    EXPECT_TRUE(queries.select(category_criterion("Stationery")).empty());
    EXPECT_EQ(queries.orderPrice(1), 600);
}

TEST_F(ShopTest, EditAndRemoveClient)
{
    commands.addClient(3, {"Elena"});
    commands.editClient(3, {"Maria"});
    EXPECT_EQ(queries.getClient(3).name, "Maria");
    commands.removeClient(3);
    EXPECT_THROW(queries.getClient(3), std::out_of_range);
}

TEST_F(ShopTest, OnlyOnlineOrderIncludesDelivery)
{
    EXPECT_EQ(online_order(1, 1, 2).totalPrice(100), 500);
    EXPECT_EQ(offline_order(1, 1, 2).totalPrice(100), 200);
}

TEST_F(ShopTest, CannotCreateOrderWithZeroQuantity)
{
    EXPECT_THROW(offline_order(1, 1, 0), std::invalid_argument);
}

TEST_F(ShopTest, CannotCreateOrderForMissingClient)
{
    EXPECT_THROW(commands.addOrder(4, std::make_unique<online_order>(1, 42, 1)),
                 std::out_of_range);
    EXPECT_THROW(queries.getOrder(4), std::out_of_range);
}

TEST_F(ShopTest, EditOrderCanChangeItsKind)
{
    commands.editOrder(1, std::make_unique<offline_order>(2, 2, 3));
    EXPECT_EQ(queries.orderPrice(1), 1500);
    EXPECT_EQ(queries.getOrder(1).getProductId(), 2);
    EXPECT_EQ(queries.getOrder(1).getClientId(), 2);
    EXPECT_EQ(queries.getOrder(1).getQuantity(), 3);
}

TEST_F(ShopTest, InvalidOrderEditKeepsOldOrder)
{
    EXPECT_THROW(commands.editOrder(1, std::make_unique<offline_order>(42, 2, 1)),
                 std::out_of_range);
    EXPECT_EQ(queries.orderPrice(1), 500);
    EXPECT_EQ(queries.getOrder(1).getProductId(), 1);
}

TEST_F(ShopTest, RemoveOrderById)
{
    commands.removeOrder(2);
    EXPECT_THROW(queries.getOrder(2), std::out_of_range);
    EXPECT_EQ(queries.count(all_criterion()), 2U);
}

TEST_F(ShopTest, CannotRemoveProductOrClientInUse)
{
    EXPECT_THROW(commands.removeProduct(1), std::logic_error);
    EXPECT_THROW(commands.removeClient(1), std::logic_error);

    commands.removeOrder(1);
    commands.removeOrder(3);
    commands.removeProduct(1);
    EXPECT_THROW(queries.getProduct(1), std::out_of_range);
}

TEST_F(ShopTest, SelectAndCountByCategory)
{
    category_criterion cr("Stationery");
    EXPECT_EQ(queries.select(cr), (std::vector<int>{1, 3}));
    EXPECT_EQ(queries.count(cr), 2U);
}

TEST_F(ShopTest, MaximumPriceIncludesTheBoundaryAndDelivery)
{
    EXPECT_EQ(queries.select(price_criterion(500)), (std::vector<int>{1, 2, 3}));
    EXPECT_EQ(queries.select(price_criterion(499)), (std::vector<int>{3}));
}

TEST_F(ShopTest, CalculateTotalAndAverage)
{
    all_criterion all;
    category_criterion missing("Books");
    EXPECT_DOUBLE_EQ(queries.total(all), 1100);
    EXPECT_DOUBLE_EQ(queries.average(all), 1100.0 / 3);
    EXPECT_DOUBLE_EQ(queries.average(missing), 0);
}

TEST_F(ShopTest, TopUsesPriceAndKeepsIdOrderForTies)
{
    EXPECT_EQ(queries.top(2), (std::vector<int>{1, 2}));
    EXPECT_EQ(queries.top(10), (std::vector<int>{1, 2, 3}));
    EXPECT_TRUE(queries.top(0).empty());
}

TEST_F(ShopTest, RemoveOnlyMatchingOrders)
{
    EXPECT_EQ(commands.removeMatching(price_criterion(100)), 1U);
    EXPECT_EQ(queries.select(all_criterion()), (std::vector<int>{1, 2}));
    EXPECT_EQ(commands.removeMatching(price_criterion(100)), 0U);
    EXPECT_EQ(queries.getProduct(1).name, "Notebook");
}
