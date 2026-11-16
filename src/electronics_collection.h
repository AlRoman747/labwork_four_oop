#pragma once
#include <vector>
#include <iostream>
#include "electronics.h"

struct TypeCount
{
    std::size_t resistors = 0;
    std::size_t capacitors = 0;
    std::size_t inductors = 0;
};

class ElectronicsCollection
{
private:
    std::vector<Electronics *> items_;

public:
    ElectronicsCollection() = default;
    ElectronicsCollection(const ElectronicsCollection &) = delete;
    ElectronicsCollection &operator=(const ElectronicsCollection &) = delete;
    ElectronicsCollection(ElectronicsCollection &&other) noexcept = default;
    ElectronicsCollection &operator=(ElectronicsCollection &&other) noexcept;
    ~ElectronicsCollection();
    void add(Electronics *item);
    size_t size() const;
    double totalMetric() const;
    TypeCount countByType() const;
    bool search(Electronics *item) const;
    void remove(Electronics *item);
    void clear();
    void printAll(std::ostream &out) const;
    void inspectSpecific(std::ostream &out) const;
};