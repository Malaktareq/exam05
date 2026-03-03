#include "searchable_tree_bag.hpp"

searchable_tree_bag::searchable_tree_bag() : tree_bag(){};

searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag &oth) : tree_bag(oth) {};

searchable_tree_bag &searchable_tree_bag::operator=(const searchable_tree_bag &oth) {
    tree_bag::operator=(oth);
    return *this;
}

searchable_tree_bag::~searchable_tree_bag() {
    tree_bag::~tree_bag();
}

bool searchable_tree_bag::has(int val) const {
    node *n = this->tree;
    while(n) {
        if (val < n->value)
            n = n->l;
        else if (val > n->value)
            n = n->r;
        else
            return true;
    }
    return false;
}