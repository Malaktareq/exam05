#include "set.hpp"

set::set() : bag(0) {}

set::set(const set &oth) {
    bag = oth.bag;
}

set &set::operator=(const set &oth) {
    if (this != &oth)
        bag = oth.bag;
    return *this;
}

set::set(searchable_bag &bag) {
    this->bag = &bag;
}
set::~set() {
    bag->~searchable_bag();
}

void set::insert(int val) {
    if (!has(val))
        bag->insert(val);
}

void set::insert(int *array, int size) {
    for (int i = 0; i < size; i++) {
        insert(array[i]);
    }
}

void set::print() const {
    bag->print();
}

void set::clear() {
    bag->clear();
}

bool set::has(int val) const {
    return bag->has(val);
}