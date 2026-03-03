#include "searchable_array_bag.hpp"

searchable_array_bag::searchable_array_bag() : array_bag(), searchable_bag() {}

searchable_array_bag::searchable_array_bag(const searchable_array_bag &oth) : array_bag(oth), searchable_bag(oth) {}

searchable_array_bag &searchable_array_bag::operator=(const searchable_array_bag &oth) {
  array_bag::operator=(oth);
  searchable_bag::operator=(oth);
  return *this;
}

searchable_array_bag::~searchable_array_bag() {}

bool searchable_array_bag::has(int val) const 
{
    for (int i =0 ; i < this->size; i++)
    {
        if (this->data[i] == val)
            return true;
    }
    return false;
}