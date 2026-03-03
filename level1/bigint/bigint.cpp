#include "bigint.hpp"

bigint::bigint()
{
  s = "0";
}

bigint::bigint(long long num)
{
  if (num = 0)
    s ="0";
  while (num > 0)
  {
    s.push_back(num% 10 +'0');
    num /= 10;
  }
  std::reverse(s.begin(),s.end());
}

bigint::bigint(const bigint& other)
{ 
    s = other.s;
}

bigint& bigint::operator=(const bigint& other)
{
  if(this != &other) 
    s = other.s;
  return (*this);
}

bigint::~bigint()
{
}

std::ostream& operator<<(std::ostream& out, const bigint& other)
{
  out << other.s;
  return (out);
}

bool bigint::operator==(const bigint& other)
{
  return (s == other.s);
}

bool bigint::operator!=(const bigint& other)
{
  return (!(s == other.s));
}

bool bigint::operator<=(const bigint& other)
{
  return ( !(*this > other));
}

bool bigint::operator>=(const bigint& other)
{
  return ( !(*this < other));
}

bool bigint::operator<(const bigint& other)
{
  if (s.size() > other.s.size())
    return false;
  if (s.size() < other.s.size())
    return true;
  return (s < other.s);
}


bool bigint::operator>(const bigint& other)
{
  if (s.size() > other.s.size())
    return true;
  if (s.size() < other.s.size())
    return false;
  return (s > other.s); 
}

bigint& bigint::operator<<=(const bigint& other)
{
  if (this->s == "0")
    return *this;
  double n =  strtod(other.s.c_str(),NULL);
  s.append( n,'0');
  return (*this);
}

bigint bigint::operator<<(const bigint& other)
{
  bigint o(*this);
  o <<= other;
  return (o);
}

bigint& bigint::operator>>=(const bigint& other)
{
  if (this->s == "0")
    return *this;
  double n = strtod(other.s.c_str(), NULL);
  while (n)
  {
    if(s.size())
      s.erase(s.size()-1);
    n--;
  }
  if (s.size() == 0)
    s = "0";
  return (*this);
}

bigint bigint::operator>>(const bigint& other)
{
  bigint o(*this);
  o >>= other;
  return o;
}

bigint& bigint::operator+=(const bigint& other)
{
  int len1 = s.size();
  int len2 = other.s.size();
  int carry = 0;
  std::string result;
  while (len1 > 0 || len2 > 0 || carry)
  {
    int sum =0;
    if (len1 > 0)
    {
      sum += s[len1 -1] - '0';
      len1--;
    }
    if (len2 > 0)
    {
      sum += other.s[len2 - 1] - '0';
      len2--;
    }
    sum += carry;
    result.push_back(sum % 10 + '0');
    carry = sum / 10;
  }
  std::reverse(result.begin(), result.end());
  this->s = result;
  return (*this);
}

bigint operator+(const bigint& s, const bigint& other)
{
  bigint d;
   int len1 = s.s.size();
  int len2 = other.s.size();
  int carry = 0;
  std::string result;
  while (len1 > 0 || len2 > 0 )
  {
    int sum =0;
    if (len1 > 0)
    {
      sum += s.s[len1 -1] - '0';
      len1--;
    }
    if (len2 > 0)
    {
      sum += other.s[len2 - 1] - '0';
      len2--;
    }
    sum += carry;
    result.push_back(sum % 10 + '0');
    carry = sum / 10;
  }
  std::reverse(result.begin(), result.end());
  d.s = result;
  return (d);
}

bigint& bigint::operator++()
{
  bigint a(1);
  *this += a;
  return (*this);
}

bigint bigint::operator++(int)
{
  bigint a(1);
  bigint d(*this);
  *this += a;
  return (d);
}


