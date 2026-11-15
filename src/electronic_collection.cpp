#include <iostream>
#include "electronics.h"
#include "electronics_collection.h"

void ElectronicsCollection::add(Electronics *item) { items_.push_back(item); }

size_t ElectronicsCollection::size() const { return items_.size(); }

bool ElectronicsCollection::search(Electronics *item) const
{
    if (item == nullptr)
        return 0;
    if (const auto *targetRes = dynamic_cast<const Resistor *>(item))
    {
        for (size_t i = 0; i < this->size(); ++i)
        {
            if (const auto *curRes = dynamic_cast<const Resistor *>(items_[i]))
            {
                if (*curRes == *targetRes)
                    return 1;
            }
        }
    }
    if (const auto *targetCap = dynamic_cast<const Capacitor *>(item))
    {
        for (size_t i = 0; i < this->size(); ++i)
        {
            if (const auto *curCap = dynamic_cast<const Capacitor *>(items_[i]))
            {
                if (*curCap == *targetCap)
                    return 1;
            }
        }
    }
    if (const auto *targetInd = dynamic_cast<const Inductor *>(item))
    {
        for (size_t i = 0; i < this->size(); ++i)
        {
            if (const auto *curInd = dynamic_cast<const Inductor *>(items_[i]))
            {
                if (*curInd == *targetInd)
                    return 1;
            }
        }
    }
    return 0;
}

void ElectronicsCollection::remove(Electronics *item)
{
    if (!search(item))
        throw std::out_of_range("object not in collection");
    std::erase(items_, item);
}

void ElectronicsCollection::clear()
{
    for (Electronics *item : items_)
    {
        delete item;
    }
    items_.clear();
}

void ElectronicsCollection::printAll(std::ostream &out) const
{
    for (const Electronics *item : items_)
    {
        out << *item;
    }
}

ElectronicsCollection::~ElectronicsCollection()
{
    clear();
}