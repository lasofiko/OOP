
#include "PlayingCard.h"
#include <utility>

PlayingCard::PlayingCard() : suit_(0), rank_(2)
{    
}

PlayingCard::PlayingCard(int suit, int rank)  :suit_(suit), rank_(rank)
{
}

int PlayingCard::getSuit() const 
{
    return suit_;
}

int PlayingCard::getRank() const 
{
    return rank_;
}

bool PlayingCard::operator==(const PlayingCard& other) const 
{
    return (suit_==other.suit_)&&(rank_==other.rank_);
}

bool PlayingCard::operator<(const PlayingCard& other) const 
{
    if (suit_<other.suit_) 
        return true;

    if (suit_>other.suit_) 
        return false;

    return rank_<other.rank_;
}

std::ostream& operator<<(std::ostream& os, const PlayingCard& card) 
{
    os<<"("<<card.getSuit()<<", "<<card.getRank()<<")";
    return os;
}


PlayingCardSet::PlayingCardSet() : data_(nullptr), size_(0), capacity_(0)
{
}

PlayingCardSet::PlayingCardSet(const PlayingCardSet& other) : data_(nullptr), size_(other.size_), capacity_(other.capacity_)
{
    if (capacity_>0)
    {
        data_=new PlayingCard[capacity_];
        for (std::size_t i=0;i<size_;++i)
        data_[i]= other.data_[i];
    }
}

PlayingCardSet::PlayingCardSet(PlayingCardSet&& other) noexcept : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
{
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

PlayingCardSet& PlayingCardSet::operator=(
    const PlayingCardSet& other) 
    {
    if(this != &other)
    {
        PlayingCardSet tmp(other);
        swap(tmp);
    }
    return *this;
}

PlayingCardSet& PlayingCardSet::operator=( PlayingCardSet&& other) noexcept 
{
    if (this!=&other)
    {
        delete[] data_;
        data_=other.data_;
        size_=other.size_;
        capacity_=other.capacity_;
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

PlayingCardSet::~PlayingCardSet() 
{
    delete[] data_;
}

void PlayingCardSet::resize()
{
    std::size_t newCapacity;

    if (capacity_==0)
        newCapacity = 1;
    else
        newCapacity=capacity_ * 2;

    PlayingCard* newData = new PlayingCard[newCapacity];
    for(std:: size_t i=0;i<size_;++i)
        newData[i]= data_[i];
    delete[] data_;
    data_= newData ;
    capacity_= newCapacity ;
}

void PlayingCardSet::swap(PlayingCardSet& other) noexcept 
{
    std:: swap(data_, other.data_);
    std:: swap(size_, other.size_);
    std:: swap(capacity_, other.capacity_);
}

std::size_t PlayingCardSet::findPosition(const PlayingCard& card) const 
    {
    std:: size_t left=0;
    std:: size_t right=size_;
    while(left<right)
    {
        std::size_t mid = left + (right - left) / 2;
        if (data_[mid]<card) left=mid+1;
        else right=mid;
    }
    return left;
}

bool PlayingCardSet::add(const PlayingCard& card) 
{
    std:: size_t pos= findPosition(card);
    if (pos<size_ && data_[pos]==card)
        return false;
    if (capacity_==size_)
        resize();

    for(std::size_t i=size_;i>pos;--i)
        data_[i]=data_[i-1];
    
    data_[pos]=card;
    ++size_;
    return true;
}

bool PlayingCardSet::remove(const PlayingCard& card) 
{
   std:: size_t pos= findPosition(card);
   if (pos>=size_||!(card==data_[pos]))
    return false;

   for (std:: size_t i=pos;i<size_-1;++i)
    data_[i] = data_[i + 1];
   
   size_--;
   return true;
}

bool PlayingCardSet::contains(const PlayingCard& card) const 
{
    std:: size_t pos=findPosition(card);
    if (pos>=size_)
        return false;
    return data_[pos]==card;
}

bool PlayingCardSet::operator()(const PlayingCard& card) const 
{
    return contains(card);
}

std::size_t PlayingCardSet::size() const 
{
    return size_;
}

bool PlayingCardSet::empty() const 
{
    return size_==0;
}

PlayingCardSet& PlayingCardSet::operator+=(const PlayingCard& card) 
{
    add(card);
    return *this;
}

PlayingCardSet& PlayingCardSet::operator-=(const PlayingCard& card) 
{
    remove(card);
    return *this;
}

PlayingCardSet PlayingCardSet::operator|(const PlayingCardSet& other) const 
    {
    PlayingCardSet result;
    std:: size_t i=0, j=0;
    while(i<size_ && j< other.size_)
    {
        if (data_[i]<other.data_[j])
        {
            result.add(data_[i]);
            ++i;
        }
        else if(other.data_[j]<data_[i])
        {
            result.add(other.data_[j]);
            ++j;
        }
        else 
        {
            result.add(data_[i]);
            ++i;
            ++j;
        }
    }
    while(i< size_)
    {
            result.add(data_[i]);
            ++i;
    }
        while(j< other.size_)
    {
            result.add(other.data_[j]);
            ++j;
    }
    return result;
}

PlayingCardSet PlayingCardSet::operator&(const PlayingCardSet& other) const 
    {
    PlayingCardSet result;
    std:: size_t i=0, j=0;
    while(i<size_ && j<other.size_)
    {
        if (data_[i]<other.data_[j]) ++i;
        else if (other.data_[j]<data_[i]) ++j;
        else 
        {
            result.add(data_[i]);
            ++i;
            ++j;    
        }
    }
    return result;
}

PlayingCardSet PlayingCardSet::operator-(const PlayingCardSet& other) const 
    {
    PlayingCardSet result;
    std:: size_t i=0, j=0;
    while(i<size_ && j<other.size_)
    {
        if (data_[i]<other.data_[j]) 
        {
            result.add(data_[i]);
            ++i;
        }
        else if (other.data_[j]<data_[i]) ++j;
        else 
        {
            ++i;
            ++j;    
        }
    }
            while(i< size_)
    {
            result.add(data_[i]);
            ++i;
    }
    return result;
}

bool PlayingCardSet::operator==(const PlayingCardSet& other) const 
    {
    if (size_!=other.size_)
        return false;
    for (std:: size_t i=0;i<size_;++i)
    {
        if (!(data_[i]==other.data_[i]))
            return false;
    }
    return true;
}

bool PlayingCardSet::operator!=(const PlayingCardSet& other) const 
    {
    return !(*this==other);
}

std::ostream& operator<<(std::ostream& os, const PlayingCardSet& set) 
{
    os<<"{";
    for( std:: size_t i=0;i<set.size_;++i)
    {        
        if(i>0)
        os<<", ";
        os<<set.data_[i];

    }
    os<<"}";
    return os;
}
