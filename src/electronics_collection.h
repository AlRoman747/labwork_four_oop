#pragma once
#include <vector>
#include <iostream>
#include "electronics.h"

class ElectronicsCollection
{
private:
    std::vector<Electronics *> items_;

public:
    ElectronicsCollection() = default;
    ElectronicsCollection(const ElectronicsCollection &) = delete;
    ElectronicsCollection &operator=(const ElectronicsCollection &) = delete;
    ElectronicsCollection(ElectronicsCollection &&other) noexcept = default;
    ElectronicsCollection &operator=(ElectronicsCollection &&other) noexcept = default;
    ~ElectronicsCollection();
    void add(Electronics *item);
    size_t size() const;
    bool search(Electronics *item) const;
    void remove(Electronics *item);
    void clear();
    void printAll(std::ostream &out) const;
};