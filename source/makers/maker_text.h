#pragma once

#include "maker.h"
#include "text_obj.h"

class maker_text : public maker
{
public:

    virtual void make_cmd(std::string value) 
    {
        text_product.change_value(value);
    }

    virtual void make_opt(std::string opt_name, std::string value) 
    {
        if(opt_name == "bc")
        {
            text_product.change_background_color(value);
        }
        else if(opt_name == "tc")
        {
            text_product.change_text_color(value);
        }
        else if(opt_name == "f")
        {
            text_product.change_font(value);
        }
        else if(opt_name == "m")
        {
            text_product.change_mod(value);
        }
        else if(opt_name == "a")
        {
            text_product.change_allignment(value);
        }
        else if(opt_name == "l")
        {
            text_product.change_length(value);
        }
        else if(opt_name == "w")
        {
            text_product.change_weight(value);
        }
        else if(opt_name == "pos")
        {
            text_product.change_position(value);
        }
    }

    product* get_instance()
    {
        return &text_product;
    }

private:
    text_obj text_product;
};