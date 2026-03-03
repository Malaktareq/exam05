#include "searchable_bag.hpp"

class set : public searchable_bag 
{
    private:
        searchable_bag *bag;
    public:
        set();
        set(const set &);
        set(const searchable_bag &);
        set &operator=(const set &);
        ~set();

        void insert(int);
        void insert(int *, int);
        void print() const;
        void clear();
        bool has(int) const;
        searchable_bag &get_bag() const ;
};