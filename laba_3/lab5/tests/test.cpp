
#include <gtest/gtest.h>
#include "tree.h"

#include <vector>
#include <utility>
#include <type_traits>

tree create_tree()
{
    tree t;

    t.insert(route("Moscow", 50, 80));
    t.insert(route("Tver", 30, 45));
    t.insert(route("Ryazan", 70, 100));
    t.insert(route("Kaluga", 20, 35));
    t.insert(route("Tula", 40, 60));
    t.insert(route("Vladimir", 60, 90));
    t.insert(route("Yaroslavl", 80, 120));

    return t;
}

std::vector<double> get_keys(const selection& s)
{
    std::vector<double> result;

    for (std::size_t i = 0; i < s.size(); ++i)
    {
        if (auto r = s[i].lock())
            result.push_back(r->getLength());
        else
            ADD_FAILURE() << "Expired route";
    }

    return result;
}

TEST(TreeTest, Insert)
{
    tree t;

    EXPECT_TRUE(t.insert(route("A", 50, 80)));
    EXPECT_EQ(t.size(), 1);
}

TEST(TreeTest, Duplicate)
{
    tree t;

    EXPECT_TRUE(t.insert(route("A", 50, 80)));
    EXPECT_FALSE(t.insert(route("B", 50, 100)));
    EXPECT_EQ(t.size(), 1);
}

TEST(TreeTest, Find)
{
    tree t = create_tree();

    auto r = t.find(route(30)).lock();

    ASSERT_NE(r, nullptr);
    EXPECT_EQ(r->getName(), "Tver");
    EXPECT_DOUBLE_EQ(r->getLength(), 30);
    EXPECT_DOUBLE_EQ(r->getTime(), 45);
}

TEST(TreeTest, FindMissing)
{
    tree t = create_tree();

    EXPECT_TRUE(t.find(route(100)).expired());
}

TEST(TreeTest, FindRemoved)
{
    tree t = create_tree();

    ASSERT_TRUE(t.remove(route(30)));
    EXPECT_TRUE(t.find(route(30)).expired());
}

TEST(TreeTest, Height)
{
    tree t;

    EXPECT_EQ(t.height(), 0);

    t.insert(route("A", 50, 80));

    EXPECT_EQ(t.height(), 1);

    t.insert(route("B", 30, 45));
    t.insert(route("C", 20, 35));

    EXPECT_EQ(t.height(), 3);
}

TEST(TreeTest, Inorder)
{
    tree t = create_tree();

    std::vector<double> expected =
        {20, 30, 40, 50, 60, 70, 80};

    EXPECT_EQ(get_keys(t.inorder()), expected);
}

TEST(TreeTest, ReverseOrder)
{
    tree t = create_tree();

    std::vector<double> expected =
        {80, 70, 60, 50, 40, 30, 20};

    EXPECT_EQ(get_keys(t.reverse_order()), expected);
}

TEST(TreeTest, RemoveLeaf)
{
    tree t = create_tree();

    ASSERT_TRUE(t.remove(route(20)));

    EXPECT_EQ(t.size(), 6);

    std::vector<double> expected =
        {30, 40, 50, 60, 70, 80};

    EXPECT_EQ(get_keys(t.inorder()), expected);
}

TEST(TreeTest, RemoveOneChild)
{
    tree t = create_tree();

    ASSERT_TRUE(t.remove(route(20)));
    ASSERT_TRUE(t.remove(route(30)));

    EXPECT_EQ(t.size(), 5);

    std::vector<double> expected =
        {40, 50, 60, 70, 80};

    EXPECT_EQ(get_keys(t.inorder()), expected);
}

TEST(TreeTest, RemoveTwoChildren)
{
    tree t = create_tree();

    t.insert(route("A", 65, 95));

    auto removed = t.find(route(50));
    auto successor = t.find(route(60));

    ASSERT_TRUE(t.remove(route(50)));

    EXPECT_EQ(t.size(), 7);
    EXPECT_TRUE(removed.expired());
    EXPECT_FALSE(successor.expired());

    EXPECT_EQ(
        successor.lock(),
        t.find(route(60)).lock()
    );

    std::vector<double> expected =
        {20, 30, 40, 60, 65, 70, 80};

    EXPECT_EQ(get_keys(t.inorder()), expected);
}

TEST(TreeTest, RemoveMissing)
{
    tree t = create_tree();

    EXPECT_FALSE(t.remove(route(100)));
    EXPECT_EQ(t.size(), 7);
}

TEST(SelectionTest, LengthCriterion)
{
    tree t = create_tree();

    len_criterion cr(50);

    selection s = t.select(cr);

    std::vector<double> expected = {20, 30, 40};

    EXPECT_EQ(s.size(), 3);
    EXPECT_EQ(get_keys(s), expected);
}

TEST(SelectionTest, EmptySelection)
{
    tree t = create_tree();

    len_criterion cr(10);

    selection s = t.select(cr);

    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);
}

TEST(SelectionTest, DifferentCriteria)
{
    tree t = create_tree();

    len_criterion cr(50);
    all_criterion all;

    selection s1 = t.select(cr);
    selection s2 = t.select(all);

    EXPECT_EQ(s1.size(), 3);
    EXPECT_EQ(s2.size(), 7);
}

TEST(SelectionTest, TreeNotModified)
{
    tree t = create_tree();

    auto size = t.size();
    auto height = t.height();
    auto keys = get_keys(t.inorder());

    len_criterion cr(50);

    selection s = t.select(cr);

    EXPECT_EQ(t.size(), size);
    EXPECT_EQ(t.height(), height);
    EXPECT_EQ(get_keys(t.inorder()), keys);
}
TEST(SelectionTest, Copy)
{
    tree t = create_tree();

    selection s = t.inorder();
    selection copy(s);

    EXPECT_EQ(get_keys(s), get_keys(copy));

    copy.push_back(t.find(route(80)));

    EXPECT_EQ(s.size(), 7);
    EXPECT_EQ(copy.size(), 8);

    ASSERT_TRUE(t.remove(route(20)));

    EXPECT_TRUE(s[0].expired());
    EXPECT_TRUE(copy[0].expired());

    selection assigned;
    assigned = s;

    EXPECT_EQ(assigned.size(), s.size());
    EXPECT_TRUE(assigned[0].expired());
}

TEST(SelectionTest, Move)
{
    tree t = create_tree();

    selection s = t.inorder();
    auto expected = get_keys(s);

    selection moved(std::move(s));

    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.capacity(), 0);
    EXPECT_EQ(get_keys(moved), expected);

    selection assigned;
    assigned = std::move(moved);

    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0);
    EXPECT_EQ(get_keys(assigned), expected);
}

TEST(SelectionTest, Expired)
{
    tree t = create_tree();

    len_criterion cr(50);

    selection s = t.select(cr);

    ASSERT_TRUE(t.remove(route(30)));

    EXPECT_EQ(s.size(), 3);

    EXPECT_FALSE(s[0].expired());
    EXPECT_TRUE(s[1].expired());
    EXPECT_FALSE(s[2].expired());
}

TEST(RouteTest, AliveCounter)
{
    EXPECT_EQ(route::cnt(), 0);

    {
        tree t = create_tree();

        EXPECT_EQ(route::cnt(), 7);

        ASSERT_TRUE(t.remove(route(50)));

        EXPECT_EQ(route::cnt(), 6);
    }

    EXPECT_EQ(route::cnt(), 0);
}
