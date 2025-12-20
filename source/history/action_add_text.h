#pragma once

#include "action.h"
#include "text_obj.h"
#include <memory>

class action_add_text : public action
{
public:
    action_add_text(text_obj* t, unsigned int slide_idx, unsigned int text_id_val)
    {
        text_data = *t;
        slide_index = slide_idx;
        text_id = text_id_val;
    }

    virtual void execute(presentation& pres)
    {
        slide* s = pres.get_slide(slide_index);
        if(s)
        {
            text_obj text_copy = text_data;
            text_copy.set_id(text_id);
            unsigned int current_count = s->get_text_count();
            if(text_id < current_count)
            {
                s->get_texts().insert(s->get_texts().begin() + text_id, text_copy);
                for(unsigned int i = text_id + 1; i < s->get_text_count(); i++)
                {
                    s->get_texts()[i].set_id(i);
                }
            }
            else
            {
                s->add_text(text_copy);
            }
        }
    }

    virtual void undo(presentation& pres)
    {
        slide* s = pres.get_slide(slide_index);
        if(s)
        {
            unsigned int text_count = s->get_text_count();
            if(text_id < text_count)
            {
                s->remove_text(std::to_string(text_id));
            }
        }
    }

private:
    text_obj text_data;
    unsigned int slide_index;
    unsigned int text_id;
};
