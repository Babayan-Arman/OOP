#pragma once

#include "action.h"
#include "slide.h"
#include <memory>

class action_remove_slide : public action
{
public:
    action_remove_slide(unsigned int idx)
    {
        index = idx;
    }

    virtual void execute(presentation& pres)
    {
        slide* s = pres.get_slide(index);
        if(s)
        {
            slide_data = create_slide_copy(s);
            pres.remove_slide(index);
        }
    }

    virtual void undo(presentation& pres)
    {
        if(slide_data)
        {
            std::unique_ptr<slide> s_copy = create_slide_copy(slide_data.get());
            pres.add_slide(std::move(s_copy), index);
        }
    }

private:
    std::unique_ptr<slide> slide_data;
    unsigned int index;

    std::unique_ptr<slide> create_slide_copy(slide* src)
    {
        if(!src)
            return nullptr;
        std::unique_ptr<slide> s = std::make_unique<slide>();
        s->position_set(std::to_string(src->get_current()));
        RGBA bg = src->get_background_color();
        std::string bg_str = std::to_string((unsigned int)bg.r) + "," +
                            std::to_string((unsigned int)bg.g) + "," +
                            std::to_string((unsigned int)bg.b) + "," +
                            std::to_string((unsigned int)bg.a);
        s->change_background_color(bg_str);
        s->change_margin_top(std::to_string(src->get_margin_top()));
        s->change_margin_bottom(std::to_string(src->get_margin_bottom()));
        s->change_margin_left(std::to_string(src->get_margin_left()));
        s->change_margin_right(std::to_string(src->get_margin_right()));
        return s;
    }
};
