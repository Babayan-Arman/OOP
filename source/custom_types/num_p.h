#pragma once

#include <iostream>
#include <string>

class num_p
{
public:
    void str_to_num (std::string number)
    {
        num = std::stoi(number);
    }

    unsigned int get_num ()
    {
        return num;
    }

private:
    unsigned int num; 
};
