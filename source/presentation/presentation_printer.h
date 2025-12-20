#pragma once

#include "presentation.h"
#include "slide.h"
#include "text_obj.h"
#include <iostream>

class presentation_printer
{
public:
    static void print_properties(presentation& pres)
    {
        std::cout << "\n=== Presentation Properties ===\n";
        std::cout << "Total slides: " << pres.get_slide_count() << "\n";
        std::cout << "Current slide index: " << pres.get_current_index() << "\n";

        if(pres.get_slide_count() > 0)
        {
            std::cout << "\nSlides:\n";
            for(unsigned int i = 0; i < pres.get_slide_count(); i++)
            {
                slide* s = pres.get_slide(i);
                if(s)
                {
                    std::cout << "  Slide " << i << ":\n";
                    std::cout << "    ID: " << s->get_current() << "\n";
                    RGBA bg = s->get_background_color();
                    std::cout << "    Background: {" << (int)bg.r << "," << (int)bg.g << "," << (int)bg.b << "," << (int)bg.a << "}\n";
                    std::cout << "    Margins - Top: " << s->get_margin_top() 
                              << ", Bottom: " << s->get_margin_bottom()
                              << ", Left: " << s->get_margin_left()
                              << ", Right: " << s->get_margin_right() << "\n";
                    std::cout << "    Texts: " << s->get_text_count() << "\n";
                    for(unsigned int j = 0; j < s->get_text_count(); j++)
                    {
                        text_obj txt = s->get_text(j);
                        std::cout << "      Text " << j << ": \"" << txt.get_value() << "\" (font: " << txt.get_font() << ")\n";
                    }
                }
            }
        }
        else
        {
            std::cout << "No slides in presentation\n";
        }
        std::cout << "================================\n\n";
    }
};
