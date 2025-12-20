#pragma once

#include "action.h"
#include "slide.h"
#include <memory>
#include <string>

class action_add_slide : public action
{
public:
    action_add_slide(std::unique_ptr<slide> s, unsigned int idx)
    {
        slide_data = std::move(s);
        index = idx;
    }

    virtual void execute(presentation& pres)
    {
        std::unique_ptr<slide> s_copy = create_slide_copy();
        pres.add_slide(std::move(s_copy), index);
    }

    virtual void undo(presentation& pres)
    {
        pres.remove_slide(index);
    }

private:
    std::unique_ptr<slide> slide_data;
    unsigned int index;

    std::unique_ptr<slide> create_slide_copy()
    {
        std::unique_ptr<slide> s = std::make_unique<slide>();
        s->position_set(std::to_string(slide_data->get_current()));
        RGBA bg = slide_data->get_background_color();
        std::string bg_str = std::to_string((unsigned int)bg.r) + "," +
                            std::to_string((unsigned int)bg.g) + "," +
                            std::to_string((unsigned int)bg.b) + "," +
                            std::to_string((unsigned int)bg.a);
        s->change_background_color(bg_str);
        s->change_margin_top(std::to_string(slide_data->get_margin_top()));
        s->change_margin_bottom(std::to_string(slide_data->get_margin_bottom()));
        s->change_margin_left(std::to_string(slide_data->get_margin_left()));
        s->change_margin_right(std::to_string(slide_data->get_margin_right()));
        return s;
    }
};
