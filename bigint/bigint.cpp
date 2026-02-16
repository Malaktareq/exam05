#include "bigint.hpp"

bigint::bigint() 
{
    str = "0";
}

bigint::bigint(std::string s) 
{
    str = s;
}

bigint::bigint(long long num) 
{
    if (num == 0) {
        str = "0";
        return;
    }
    while(num > 0)
    {
        int tmp = num % 10;
        num /= 10;
        str += tmp + '0';
    }
    std::reverse(str.begin(), str.end());
}

bigint::~bigint() 
{

}

bigint& bigint::operator=(const bigint& other)
{
    if (this != &other) 
        str = other.str;
    return *this;
}

bigint::bigint(const bigint& other) 
{
    str = other.str;
}

bool bigint::operator==(const bigint& other)
{
    return(str == other.str);
}

bool bigint::operator<=(const bigint& other)
{
    return(!(this > &other));
}

bool bigint::operator>=(const bigint& other)
{

    return(!(this < &other));
}

bool bigint::operator!=(const bigint& other)
{
    return(str != other.str);
}

bool bigint::operator>(const bigint& other)
{
    if (this->str.size() > other.str.size())
        return true;
    if (this->str.size() < other.str.size())
        return false;
    return(str > other.str);
}

bool bigint::operator<(const bigint& other)
{
    if (this->str.size() > other.str.size())
        return false;
    if (this->str.size() < other.str.size()) 
        return true;
    return(str < other.str);
}

std::ostream& operator<<(std::ostream& out , const bigint& other)
{
    out << other.str;
    return out;
}

bigint& bigint::operator<<=(const bigint& other)
{
    if ( this->str == "0" )
        return *this;
    long long num = std::strtod(other.str.c_str(), NULL);
    str.append(num, '0');
    return *this;
}

bigint& bigint::operator>>=(const bigint& other)
{
    double num = std::strtod(other.str.c_str(), NULL);
    while (num > 0)
    {
        if (!str.empty()) {
            str.erase(str.size() - 1);
        }
        num--;
    }
    if (str.empty()) {
        str = "0";
    }
    return *this;
}

bigint bigint::operator<<(const bigint& other)
{
    bigint result = *this;
    result <<= other;
    return result;
}
bigint bigint::operator>>(const bigint& other)
{
    bigint result = *this;
    result >>= other;
    return result;
}

bigint bigint::operator++() 
{
    int n = this->str.length();
    bool carry = true;

    for (int i = n - 1; i >= 0; --i)
    {
        if (this->str[i] < '9')
        {
            this->str[i]++;
            carry = false; 
            break;
        } 
        else 
            this->str[i] = '0';
    }
    if (carry)
        this->str.insert(0, 1, '1');
    return *this;
}

bigint bigint::operator++(int) {
    bigint temp = *this;
    int n = this->str.length();
    bool carry = true;

    for (int i = n - 1; i >= 0; --i)
    {
        if (this->str[i] < '9')
        {
            this->str[i]++;
            carry = false; 
            break;
        } 
        else
            this->str[i] = '0';
    }
    if (carry)
    {
        this->str.insert(0, 1, '1');
    }
    return temp;
}

bigint operator+(const bigint& a, const bigint& b)
{
    bigint result;
    std::string str1 = a.str;
    std::string str2 = b.str;
    std::string result_str;
    int carry = 0;
    int i = str1.length() - 1;
    int j = str2.length() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) {
            sum += str1[i] - '0';
            i--;
        }
        if (j >= 0) {
            sum += str2[j] - '0';
            j--;
        }
        result_str.push_back((sum % 10) + '0');
        carry = sum / 10;
    }
    std::reverse(result_str.begin(), result_str.end());
    result.str = result_str;
    return result;
}

bigint& bigint::operator+=(const bigint& other)
{
    *this = *this + other; 
    return *this;
}
