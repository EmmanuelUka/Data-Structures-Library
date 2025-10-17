#include "map.hpp"


map::map(){
    for(int i =0; i <MAP_SIZE; ++i){
        country[i] = none;
        for(int j = 0; j<MAP_SIZE; ++j) neighbor[i][j] = false;
    }
}

//ENSURES: Retval == TRUE if no adjacent country is the smae color
bool map::isValidColoring(int toColor, color hue) const{
    for(int i =0; i <numOfCountries; ++i){
        if(neighbor[toColor][i] && (country[i] == hue))
            return false;
    }
    return true;
}

std::ostream& operator<<(std::ostream& out, color hue){
    switch (hue.c){
        case 0: out<<"red";
        break;

        case 1: out<<"blue";
        break;

        case 2: out<<"green";
        break;

        case 3: out<<"yellow";
        break;

        case 4: out<<"none";
        
    }

    return out;
}


std::istream &operator>>(std::istream &in, map &m)
{
    in >> m.numOfCountries;
    for (int i = 0; i < m.numOfCountries; ++i)
    {
        for (int j = 0; j < m.numOfCountries; ++j)
        {
            int temp;
            in >> temp;
            std::cout << temp;
            if (temp == 1)
            {
                m.neighbor[i][j] = true;
            }
            else
            {
                m.neighbor[i][j] = false;
            }
        }
    }
    return in;
}

std::ostream &operator<<(std::ostream &out, const map &m)
{
    int i;
    std::cout << std::endl;
    out << "Number of Countries: " << m.numOfCountries << std::endl;
    for (int i = 0; i < m.numOfCountries; ++i)
    {
        out << "country: " << i << " is " << m.country[i] << std::endl;
    }
    return out;
}