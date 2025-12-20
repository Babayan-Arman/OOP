#pragma once

#include "maker.h"
#include <string>
#include <iostream>
#include "../application/application.h"
#include "../presentation/presentation_printer.h"
#include "../custom_types/num_p.h"

class application;

class maker_print : public maker
{
public:
    virtual void make_cmd(std::string value)
    {
        if(value.empty() || value == "none")
        {
            print_all = true;
        }
        else
        {
            num_p temp;
            temp.str_to_num(value);
            slide_index = temp.get_num();
            print_all = false;
        }
    }
    virtual void make_opt(std::string opt_name, std::string value)
    {
    }

    product* get_instance()
    {
        application& app = application::get_instance();
        presentation& pres = app.get_presentation();

        if(print_all)
        {
            presentation_printer::print_properties(pres);
        }
        else
        {
            if(slide_index >= pres.get_slide_count())
            {
                std::cout << "Invalid slide index: " << slide_index << "\n";
                return nullptr;
            }

            slide* s = pres.get_slide(slide_index);
            if(s)
            {
                std::cout << "\n=== Slide " << slide_index << " Properties ===\n";
                std::cout << "ID: " << s->get_current() << "\n";
                RGBA bg = s->get_background_color();
                std::cout << "Background: {" << (int)bg.r << "," << (int)bg.g << "," << (int)bg.b << "," << (int)bg.a << "}\n";
                std::cout << "Margins - Top: " << s->get_margin_top() 
                        << ", Bottom: " << s->get_margin_bottom()
                        << ", Left: " << s->get_margin_left()
                        << ", Right: " << s->get_margin_right() << "\n";
                std::cout << "Texts: " << s->get_text_count() << "\n";
                for(unsigned int j = 0; j < s->get_text_count(); j++)
                {
                    text_obj txt = s->get_text(j);
                    std::cout << "  Text " << j << ": \"" << txt.get_value() << "\" (font: " << txt.get_font() << ")\n";
                }
                std::cout << "================================\n\n";
            }
            else
            {
                std::cout << "Slide at index " << slide_index << " not found\n";
            }
        }

        return nullptr;
    }
private:
    bool print_all;
    unsigned int slide_index;
};
