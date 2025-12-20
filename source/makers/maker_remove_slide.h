#pragma once

#include "maker.h"
#include <string>
#include <iostream>
#include "../application/application.h"
#include "../history/action_remove_slide.h"
#include "../custom_types/num_p.h"

class application;

class maker_remove_slide : public maker
{
public:
    virtual void make_cmd(std::string value)
    {
        application& app = application::get_instance();
        presentation& pres = app.get_presentation();

        if(value.empty() || value == "none")
        {
            slide_index = pres.get_current_index();
        }
        else
        {
            num_p temp;
            temp.str_to_num(value);
            slide_index = temp.get_num();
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

        if(slide_index >= pres.get_slide_count())
        {
            std::cout << "Invalid slide index: " << slide_index << "\n";
            return nullptr;
        }

        std::unique_ptr<action_remove_slide> act = std::make_unique<action_remove_slide>(slide_index);
        act->execute(pres);
        hist.push_action(std::move(act));

        std::cout << "Removed slide at index " << slide_index << "\n";

        return nullptr;
    }
private:
    unsigned int slide_index;
};
