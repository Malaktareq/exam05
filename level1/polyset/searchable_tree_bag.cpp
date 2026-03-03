#include "searchable_tree_bag.hpp"

searchable_tree_bag::searchable_tree_bag() : tree_bag(), searchable_bag() {}

searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag &oth) : tree_bag(oth), searchable_bag(oth) {}

searchable_tree_bag &searchable_tree_bag::operator=(const searchable_tree_bag &oth) {
  tree_bag::operator=(oth);
  searchable_bag::operator=(oth);
  return *this;
}

searchable_tree_bag::~searchable_tree_bag() {}

bool searchable_tree_bag::has(int val) const {
    if (!this->tree)
        return false;
    node *current = this->tree;
    while (current) 
    {
        if (current->value == val)
            return true;
        else if (current->value > val)
            current = current->l;
        else
            current = current->r;
    }
    return false;
}