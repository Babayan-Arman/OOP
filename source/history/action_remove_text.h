#pragma once

#include "action.h"
#include "text_obj.h"
#include <memory>

class action_remove_text : public action
{
public:
    action_remove_text(text_obj* t, unsigned int slide_idx, unsigned int text_idx)
    {
        text_data = *t;
        slide_index = slide_idx;
        text_index = text_idx;
    }

    virtual void execute(presentation& pres)
    {
        slide* s = pres.get_slide(slide_index);
        if(s)
        {
            s->remove_text(std::to_string(text_index));
        }
    }

    virtual void undo(presentation& pres)
    {
        slide* s = pres.get_slide(slide_index);
        if(s)
        {
            text_obj text_copy = text_data;
            s->add_text(text_copy);
        }
    }

private:
    text_obj text_data;
    unsigned int slide_index;
    unsigned int text_index;
};
