#pragma once

#include "maker.h"
#include "slide.h"

class maker_slide : public maker
{
public:
    
    virtual void make_cmd(std::string value) 
    {
        if(value == "none")
            slide_product.default_set();
        else
            slide_product.position_set(value);
    }

    virtual void make_opt(std::string opt_name, std::string value) 
    {
        if(opt_name == "bc")
        {
            slide_product.change_background_color(value);
        }
        else if(opt_name == "mt")
        {
            slide_product.change_margin_top(value);
        }
        else if(opt_name == "ml")
        {
            slide_product.change_margin_left(value);
        }
        else if(opt_name == "mb")
        {
            slide_product.change_margin_bottom(value);
        }
        else if(opt_name == "mr")
        {
            slide_product.change_margin_right(value);
        }
    }

    product* get_instance()
    {
        return &slide_product;
    }
private:
    slide slide_product;
};