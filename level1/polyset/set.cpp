#include "set.hpp"

set::set() : searchable_bag() {}

set::set(const set &oth) : searchable_bag(oth) {}

set &set::operator=(const set &oth) {
  searchable_bag::operator=(oth);
  return *this;
}
set::set(const searchable_bag &oth) : searchable_bag(oth) {}
set::~set() {}

void set::insert(int val)
{
    if (!this->has(val))
        bag->insert(val);
}

bool set::has(int val) const
{
    return bag->has(val);
}

void set::insert(int *vals, int size)
{
    for (int i = 0; i < size; i++)
        insert(vals[i]);
}

void set::print() const
{
    bag->print();
}

void set::clear()
{
    bag->clear();
}

searchable_bag &set::get_bag() const
{
    return *bag;
}