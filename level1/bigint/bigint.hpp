#ifndef BIGINT_HPP
#define BIGINT_HPP
#include <iostream>
#include <algorithm>
#include <string>
class bigint
{
  public:
    std::string s;
    bigint();
    bigint(long long n);
    bigint(const bigint&  other);
    bigint& operator=(const bigint& other);
    ~bigint();
    
    bool operator==(const bigint& other);
    bool operator!=(const bigint& other);
    bool operator<=(const bigint& other);
    bool operator>=(const bigint& other);
    bool operator<(const bigint& other);
    bool operator>(const bigint& other);
    
    bigint& operator<<=(const bigint& other);
    bigint operator<<(const bigint& other);
    bigint& operator>>=(const bigint& other);
    bigint operator>>(const bigint& other);
    
    bigint& operator+=(const bigint& other);
    
    bigint& operator++();
    bigint operator++(int);
    
};
bigint operator+(const bigint& s, const bigint& other);
std::ostream& operator<<(std::ostream& out, const bigint& other);
#endif
