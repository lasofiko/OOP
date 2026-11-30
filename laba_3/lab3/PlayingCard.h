
#ifndef PLAYING_CARD_H
#define PLAYING_CARD_H

#include <iostream>
#include <cstddef>

class PlayingCard {
private:
    int suit_;  
    int rank_;  

public:
    PlayingCard();
    PlayingCard(int suit, int rank);

    int getSuit() const;
    int getRank() const;

    bool operator==(const PlayingCard& other) const;
    bool operator<(const PlayingCard& other) const;

    friend std:: ostream& operator<<(std:: ostream& os, const PlayingCard& card);
};

class PlayingCardSet {
private:
    PlayingCard* data_;
    std:: size_t size_;
    std:: size_t capacity_;

    void resize();
    void swap(PlayingCardSet& other) noexcept;

    std:: size_t findPosition(const PlayingCard& card) const;

public:

    PlayingCardSet();
    PlayingCardSet(const PlayingCardSet& other);
    PlayingCardSet(PlayingCardSet&& other) noexcept;

    PlayingCardSet& operator=(const PlayingCardSet& other);
    PlayingCardSet& operator=(PlayingCardSet&& other) noexcept;

    ~PlayingCardSet();

    bool add(const PlayingCard& card);
    bool remove(const PlayingCard& card);
    bool contains(const PlayingCard& card) const;

    bool operator()(const PlayingCard& card) const;

    std:: size_t size() const;
    bool empty() const;

    PlayingCardSet& operator+=(const PlayingCard& card);
    PlayingCardSet& operator-=(const PlayingCard& card);


    PlayingCardSet operator|(const PlayingCardSet& other) const;
    PlayingCardSet operator&(const PlayingCardSet& other) const;
    PlayingCardSet operator-(const PlayingCardSet& other) const;


    bool operator==(const PlayingCardSet& other) const;
    bool operator!=(const PlayingCardSet& other) const;

    friend std:: ostream& operator<<(std:: ostream& os, const PlayingCardSet& set);
};

#endif
