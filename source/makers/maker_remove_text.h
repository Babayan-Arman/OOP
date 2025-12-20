#pragma once

#include "maker.h"
#include <string>
#include <iostream>
#include "../application/application.h"
#include "../history/action_remove_text.h"
#include "../custom_types/num_p.h"

class application;

class maker_remove_text : public maker
{
public:
    virtual void make_cmd(std::string value)
    {
        application& app = application::get_instance();
        presentation& pres = app.get_presentation();

        slide_index = pres.get_current_index();
        slide* current_slide = pres.get_current_slide();

        if(value.empty() || value == "none")
        {
            if(current_slide && current_slide->get_text_count() > 0)
            {
                text_index = current_slide->get_text_count() - 1;
            }
            else
            {
                text_index = 0;
            }
        }
        else
        {
            num_p temp;
            temp.str_to_num(value);
            text_index = temp.get_num();
        }
    }
    virtual void make_opt(std::string opt_name, std::string value)
    {
    }

    product* get_instance()
    {
        application& app = application::get_instance();
        presentation& pres = app.get_presentation();
        history& hist = app.get_history();

        slide* s = pres.get_slide(slide_index);
        if(!s)
        {
            std::cout << "Slide at index " << slide_index << " not found\n";
            return nullptr;
        }

        if(text_index >= s->get_text_count())
        {
            std::cout << "Invalid text index: " << text_index << " (slide has " << s->get_text_count() << " texts)\n";
            return nullptr;
        }

        text_obj txt = s->get_text(text_index);

        std::unique_ptr<action_remove_text> act = std::make_unique<action_remove_text>(&txt, slide_index, text_index);
        act->execute(pres);
        hist.push_action(std::move(act));

        std::cout << "Removed text at index " << text_index << " from slide " << slide_index << "\n";

        return nullptr;
    }
private:
    unsigned int text_index;
    unsigned int slide_index;
};
