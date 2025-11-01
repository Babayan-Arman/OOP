#pragma once

#include <iostream>
#include <string>
#include <unordered_set>
#include <unordered_map>

struct RGBA
{
    unsigned char r,g,b,a;
};

class color
{
public:
    color() 
    {
        value = {255,255,255,255};
    }

    static bool check_num (std::string number)
    {
        return std::stoi(number) < 256;
    }
    
    static void print_color ()
    {
        for(auto x : color::color_name_to_RGBA)
        {
            std::cout << "\t#-> " << x.first << "\t - >  {" << (int)x.second.r << ", " << (int)x.second.g << ", " << (int)x.second.b << ", " << (int)x.second.a << "} " <<  "\n"; 
        }
    } 

    static bool check_color_name(std::string name)
    {
        return color_name_to_RGBA.find(name) != color_name_to_RGBA.end();
    }

    //for me
    void print_value()
    {
        std::cout << "red = " << (int)value.r << "\n" 
                  << "green = " << (int)value.g << "\n" 
                  << "blue = " << (int)value.b << "\n" 
                  << "tp = " << (int)value.a << "\n" ;
    }
    
    void str_to_color(std::string number)
    {
        int i = 0;
        char temp = number[i++];
        if(!(temp >= '0' && temp <= '9'))
        {
            value = color::color_name_to_RGBA.find(number)->second;
        }    
        else 
        {
            std::string temp_num = "";
            while(temp >= '0' && temp <= '9')
            {
                temp_num.push_back(temp);
                temp = number[i++];
            }
            value.r = std::stoi(temp_num);
            temp_num = "";
            temp = number[i++];

            while(temp >= '0' && temp <= '9')
            {
                temp_num.push_back(temp);
                temp = number[i++];
            }
            value.g = std::stoi(temp_num);
            temp_num = "";
            temp = number[i++];

            while(temp >= '0' && temp <= '9' )
            {
                temp_num.push_back(temp);
                temp = number[i++];
            }
            value.b = std::stoi(temp_num);
            if(i >= number.size()) 
                return;
            temp_num = "";
            temp = number[i++];
           
            while(temp >= '0' && temp <= '9' )
            {
                temp_num.push_back(temp);
                temp = number[i++];
            }
            value.a = std::stoi(temp_num);
            // if(i >= number.size()) 
            //     return;
            temp_num = "";
            temp = number[i++];

        }
    }
    
    void change_red(std::string red)
    {
        value.r = std::stoi(red);
    }

    void change_green(std::string green)
    {
        value.g = std::stoi(green);
    }


    void change_blue(std::string blue)
    {
        value.b = std::stoi(blue);
    }


    void change_transparency(std::string transparency)
    {
        value.a = std::stoi(transparency);
    }

    RGBA get_color()
    {
        return value;
    }

    
    ~color() {}
private:
    RGBA value;
    static const std::unordered_map<std::string,RGBA> color_name_to_RGBA;

};


const std::unordered_map<std::string,RGBA> color::color_name_to_RGBA = { {"red", {255,0,0,255}},
                                                                         {"blue",{0,0,255,255}},
                                                                         {"yellow",{255,255,0,255}},
                                                                         {"black",{0,0,0,255}},
                                                                         {"grey",{128,128,128,255}},
                                                                         {"green",{0,255,0,255}},
                                                                         {"purple",{128,0,128,255}},
                                                                         {"orange",{255,165,0,255}},
                                                                         {"white",{255,255,255,255}},
                                                                        };