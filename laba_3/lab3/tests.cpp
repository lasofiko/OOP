#include <gtest/gtest.h>
#include "PlayingCard.h"

TEST(PlayingCardTest, DefaultConstructor)
{
    PlayingCard card;

    EXPECT_EQ(card.getSuit(), 0);
    EXPECT_EQ(card.getRank(), 2);
}

TEST(PlayingCardTest, ParameterizedConstructor)
{
    PlayingCard card(1, 13);

    EXPECT_EQ(card.getSuit(), 1);
    EXPECT_EQ(card.getRank(), 13);
}

TEST(PlayingCardSetTest, EmptySet)
{
    PlayingCardSet cards;

    EXPECT_TRUE(cards.empty());
    EXPECT_EQ(cards.size(), 0);
}

TEST(PlayingCardSetTest, AddCard)
{
    PlayingCardSet cards;
    PlayingCard card(0, 5);

    EXPECT_TRUE(cards.add(card));
    EXPECT_EQ(cards.size(), 1);
    EXPECT_TRUE(cards.contains(card));
}

TEST(PlayingCardSetTest, DuplicateCard)
{
    PlayingCardSet cards;
    PlayingCard card(0, 5);

    EXPECT_TRUE(cards.add(card));
    EXPECT_FALSE(cards.add(card));

    EXPECT_EQ(cards.size(), 1);
}
TEST(PlayingCardSetTest, SortedInsertion)
{
    PlayingCardSet cards;

    cards.add(PlayingCard(1, 13));
    cards.add(PlayingCard(0, 5));
    cards.add(PlayingCard(0, 2));

    std::ostringstream os;
    os << cards;

    EXPECT_EQ(os.str(), "{(0, 2), (0, 5), (1, 13)}");
}