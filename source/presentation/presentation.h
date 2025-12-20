#pragma once

#include "slide.h"
#include <vector>
#include <memory>

class presentation
{
public:
    presentation()
    {
        current_slide_index = 0;
    }

    void add_slide(std::unique_ptr<slide> s, unsigned int index)
    {
        if(index >= slides.size())
        {
            slides.push_back(std::move(s));
            current_slide_index = slides.size() - 1;
        }
        else
        {
            slides.insert(slides.begin() + index, std::move(s));
            for(unsigned int i = index + 1; i < slides.size(); i++)
            {
                slides[i]->shift_right();
            }
            current_slide_index = index;
        }
    }

    void remove_slide(unsigned int index)
    {
        if(index >= slides.size())
            return;

        slides.erase(slides.begin() + index);
        for(unsigned int i = index; i < slides.size(); i++)
        {
            slides[i]->shift_left();
        }
        if(current_slide_index >= index)
        {
            if(current_slide_index > 0)
                current_slide_index--;
            else if(slides.size() > 0)
                current_slide_index = 0;
            else
                current_slide_index = 0;
        }
        if(current_slide_index >= slides.size() && slides.size() > 0)
        {
            current_slide_index = slides.size() - 1;
        }
    }

    slide* get_current_slide()
    {
        if(slides.empty())
            return nullptr;
        return slides[current_slide_index].get();
    }

    slide* get_slide(unsigned int index)
    {
        if(index >= slides.size())
            return nullptr;
        return slides[index].get();
    }

    unsigned int get_current_index()
    {
        return current_slide_index;
    }

    void set_current_index(unsigned int index)
    {
        if(index < slides.size())
            current_slide_index = index;
    }

    unsigned int get_slide_count()
    {
        return slides.size();
    }

    std::vector<std::unique_ptr<slide>>& get_slides()
    {
        return slides;
    }

private:
    std::vector<std::unique_ptr<slide>> slides;
    unsigned int current_slide_index;
};
