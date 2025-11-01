#pragma once

#include <iostream>
#include <string>


class coord2 
{
public:
    void str_to_coord (std::string number)
    {
        std::string temp_num = "";
        char temp;
        int q = 0;
        for(int i = 0; i < number.size(); i++ )
        {
            temp = number[i];
           
            if(temp >= '0' && temp <= '9')
            {
                temp_num.push_back(temp);
            }
            else
            {
                
                num[q++] = std::stoi(temp_num);
                temp_num = "";
            }
        }
        if(!temp_num.empty()) 
            num[q] = std::stoi(temp_num);
       
    }

    unsigned int* get_coord2 ()
    {
        return num;
    }

private:
    unsigned int num[4];  
};