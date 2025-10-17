#ifndef CS2_MAP_
#define CS2_MAP_
#include <iostream>
#include <fstream>

const int MAP_SIZE = 10;

enum palette
{
    red,
    blue,
    green,
    yellow,
    none
};

class color
{
public:
    color() : c(none) {};
    color(palette x) : c(x) {};
    color &operator++()
    {
        c = palette(int(c + 1));
        return *this;
    };
    bool operator==(color rhs) const { return c == rhs.c; }

    friend std::ostream &operator<<(std::ostream &, color);

private:
    palette c;
};

class map
{
public:
    map();
    bool isValidColoring(int, color) const;
    void colorCountry(int i, color hue) { country[i] = hue; };
    int numberOfcountries() const { return numOfCountries; }

    friend std::ostream &operator<<(std::ostream &, const map &);
    friend std::istream &operator>>(std::istream &, map &);

private:
    int numOfCountries;
    color country[MAP_SIZE];
    bool neighbor[MAP_SIZE][MAP_SIZE];
};

#endif