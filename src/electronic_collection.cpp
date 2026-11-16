#include <iostream>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include "electronics.h"
#include "electronics_collection.h"

ElectronicsCollection &ElectronicsCollection::operator=(ElectronicsCollection &&other) noexcept
{
    if (this != &other)
    {
        clear();
        items_ = std::move(other.items_);
        other.items_.clear();
    }
    return *this;
}

void ElectronicsCollection::add(Electronics *item)
{
    if (item == nullptr)
        throw std::invalid_argument("item is nullptr");
    if (std::find(items_.begin(), items_.end(), item) != items_.end())
        throw std::invalid_argument("item is already in collection");
    items_.push_back(item);
}

size_t ElectronicsCollection::size() const { return items_.size(); }

double ElectronicsCollection::totalMetric() const
{
    double sum = 0;
    for (const Electronics *item : items_)
        sum += item->metric();
    return sum;
}

TypeCount ElectronicsCollection::countByType() const
{
    TypeCount count;
    for (const Electronics *item : items_)
    {
        if (dynamic_cast<const Resistor *>(item))
            ++count.resistors;
        else if (dynamic_cast<const Capacitor *>(item))
            ++count.capacitors;
        else if (dynamic_cast<const Inductor *>(item))
            ++count.inductors;
    }
    return count;
}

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
    const auto it = std::find(items_.begin(), items_.end(), item);
    if (it == items_.end())
        throw std::out_of_range("object not in collection");
    delete *it;
    items_.erase(it);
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

void ElectronicsCollection::inspectSpecific(std::ostream &out) const
{
    for (const Electronics *item : items_)
    {
        if (const auto *res = dynamic_cast<const Resistor *>(item))
            out << "Resistor tolerance: " << res->tolerance() << "%\n";
        else if (const auto *cap = dynamic_cast<const Capacitor *>(item))
            out << "Capacitor electrolytic: " << (cap->isElectrolytic() ? "Yes" : "No") << "\n";
        else if (const auto *ind = dynamic_cast<const Inductor *>(item))
            out << "Inductor air core: " << (ind->isAirCore() ? "Yes" : "No") << "\n";
    }
}

ElectronicsCollection::~ElectronicsCollection()
{
    clear();
}