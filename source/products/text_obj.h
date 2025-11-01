#pragma once

#include "product.h"
#include "text.h"
#include "coord.h"
#include "num_p.h"

class text_obj : public product 
{
public:

    product* get_product () 
    {
        return this;
    }


    text_obj()
    {
        this->position.str_to_coord("0,0");
        weight.str_to_num("1");
        length.str_to_num("1");
        background_color.str_to_color("255,255,255,255");
    }

    //when we remove text
    void shift_left()
    {
        id--;
    }

    void change_position(std::string position)
    {
        this->position.str_to_coord(position);
    }

    void set_id(unsigned int text_id)
    {
        id = text_id;
    }
    
    void change_value (std::string value)
    {
        this->value.set_value(value);
    }

    void change_mod (std::string mod)
    {
        value.set_mod(mod);
    }

    void change_font (std::string font)
    {
        value.set_font(font);
    }

    void change_allignment (std::string allignment)
    {
        value.set_allignment(allignment);
    }

    void change_text_color (std::string input)
    {
        value.set_color(input);
    }
    
    void change_background_color (std::string input)
    {
        background_color.str_to_color(input);
    }

    void change_length (std::string input)
    {
        length.str_to_num(input);
    }

    void change_weight (std::string input)
    {
        weight.str_to_num(input);
    }

    
    std::string get_value ()
    {
        return value.get_value();
    }

    std::string get_mod ()
    {
        return value.get_mod();
    }

    std::string get_font ()
    {
        return value.get_font();
    }

    std::string get_allignment ()
    {
        return value.get_allignment();
    }

    RGBA get_text_color()
    {
        return value.get_color();
    }

    RGBA get_background_color()
    {
        return background_color.get_color();
    }

    unsigned int get_length ()
    {
        length.get_num();
    }

    unsigned int get_weight ()
    {
        weight.get_num();
    }

    unsigned int* get_position()
    {
        return position.get_coord();
    }

    //use for product test
    void print_text()
    {
        std::cout << "from text\n";
    }
private:
    text value;
    unsigned int id;
    num_p weight;
    num_p length;
    coord position;
    color background_color;
};