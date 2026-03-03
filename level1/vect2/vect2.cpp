#include "vect2.hpp"

vect2::vect2()
{
    x =0;
    y =0;
}

vect2::vect2(int x, int y)
{
    this->x = x;
    this->y =y;
}

vect2::vect2(const vect2& other)
{
    this->x = other.x;
    this->y = other.y;
}
vect2& vect2::operator=(const vect2& other)
{
    if (this != &other)
    {
        x = other.x;
        y = other.y;
    }
    return (*this);
}

vect2::~vect2()
{

}

std::ostream& operator<<(std::ostream& out, const vect2& v)
{
    out <<"{" << v.x << ", " << v.y << "}" << std::endl;
    return out;
}

int& vect2::operator[](int index) 
{
    if (index == 0)
        return x;
    else
        return y;
}

int vect2::operator[](int index) const
{
    if (index == 0)
        return x;
    else
        return y;
}

vect2& vect2::operator++()
{
    x++;
    y++;
    return(*this);
}

vect2 vect2::operator++(int)
{
    vect2 other(*this);

    this->x++;
    this->y++;
    return (other);
}

vect2 vect2::operator--(int)
{
    vect2 other(*this);

    this->x--;
    this->y--;
    return (other);
}

vect2& vect2::operator--()
{
    x--;
    y--;
    return(*this);
}

vect2 vect2::operator+=(const vect2& other)
{
    this-> x += other.x;
    this->y += other.y;
    return (*this);
}

vect2 vect2::operator-=(const vect2& other)
{
    this-> x -= other.x;
    this->y -= other.y;
    return (*this);
}

vect2 vect2::operator*=(int num)
{
    this-> x *= num;
    this->y *=num;
    return (*this);
}

vect2 vect2::operator*(int num) const
{
    vect2 other;

    other.x = num * x;
    other.y = num * y;
    return (other);
}

vect2 vect2::operator+(int num)
{
    vect2 other;

    other.x = num + x;
    other.y = num + y;
    return (other);
}

vect2 vect2::operator+(const vect2& other) const
{
   vect2 v;
    v.x = x + other.x;
    v.y = y + other.y;

    return (v);    
}

vect2 vect2::operator-(int num)
{
    vect2 other;

    other.x = num - x;
    other.y = num - y;
    return (other);  
}

vect2 vect2::operator-(const vect2& other) const
{
    vect2 v;
    v.x = x - other.x;
    v.y = y - other.y;

    return (v);      
}
vect2 operator*(int num, const vect2& v)
{
    vect2 v1;
    
    v1.x = v.x * num;
    v1.y = v.y * num;

    return (v1);
}

vect2 operator-(const vect2& v)
{
    vect2 v1;
    
    v1.x = v.x * -1;
    v1.y = v.y * -1;

    return (v1);  
}

bool vect2::operator==(const vect2& other)
{
    return ( (x == other.x) & (y ==other.y));
}

bool vect2::operator!=(const vect2& other)
{
    return (!(*this == other));
}