#ifndef SET_HPP
#define SET_HPP
#include "searchable_bag.hpp"

class set{
    private:
    searchable_bag *bag;

    public:
    set();
    set(const set &oth);
    set(searchable_bag &bag);
    set &operator=(const set &oth);
    ~set();

    void insert(int val);
    void insert(int *array, int size);
    void print() const;
    void clear();
    bool has(int val) const;
    searchable_bag &get_bag() const {
        return *bag;
    }
};

#endif