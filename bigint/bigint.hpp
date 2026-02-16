#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
class bigint{
    public:
        std::string str;
    bigint();
    bigint(std::string s);
    bigint(long long s);
    ~bigint();
    bigint& operator=(const bigint& other);
    bigint(const bigint& other);
    bool operator==(const bigint& other);
    bool operator!=(const bigint& other);
    bool operator<=(const bigint& other);
    bool operator>=(const bigint& other);
    bool operator>(const bigint& other);
    bool operator<(const bigint& other);
    bigint operator<<(const bigint& other);
    bigint operator>>(const bigint& other);
    bigint& operator<<=(const bigint& other);
    bigint& operator>>=(const bigint& other);
    bigint operator++();
    bigint operator++(int);
    bigint& operator+=(const bigint& other);
};    


std::ostream& operator<<(std::ostream& out , const bigint& other);
bigint operator+(const bigint& a, const bigint& b);
#endif