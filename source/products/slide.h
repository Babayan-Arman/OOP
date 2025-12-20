#pragma once

#include "product.h"
#include "num_p.h"
#include "color.h"
#include "text_obj.h"
#include <vector>

class slide : public product
{
public:

    product* get_product () 
    {
        return this;
    }

    slide()
    {
        slides_count++;
        margin_top.str_to_num("0");
        margin_bottom.str_to_num("0");
        margin_left.str_to_num("0");
        margin_right.str_to_num("0");
        texts.reserve(10);
        text_id = 0;
        shape_id = 0;
        lines_id = 0;
    }
    void position_set (std::string position)
    {
        num_p temp;
        temp.str_to_num(position);
        id = temp.get_num();
    }

    void default_set ()
    {
        id = slides_count - 1;
    }

    ~slide()
    {
        slides_count--;
    }

    void shift_left()
    {
        id--;
    }

    void shift_right()
    {
        id++;
    }

    static unsigned int get_next ()
    {
        return slides_count;
    }

    unsigned int get_current ()
    {
        return id;
    }

    void change_background_color(std::string input)
    {
        background_color.str_to_color(input);
    }

    RGBA get_background_color()
    {
        return background_color.get_color();
    }

    void show_background_color()
    {
        RGBA temp = get_background_color();
        std::cout << "{" << temp.r << ", " 
                         << temp.g << ", "
                         << temp.b << ", "
                         << temp.a << "}\n";  
    }

    void change_margin_top(std::string input)
    {
        margin_top.str_to_num(input);
    }

    unsigned int get_margin_top()
    {
        return margin_top.get_num();
    }

    void change_margin_bottom(std::string input)
    {
        margin_bottom.str_to_num(input);
    }

    unsigned int get_margin_bottom()
    {
        return margin_bottom.get_num();
    }

    void change_margin_left(std::string input)
    {
        margin_left.str_to_num(input);
    }

    unsigned int get_margin_left()
    {
        return margin_left.get_num();
    }

    void change_margin_right(std::string input)
    {
        margin_right.str_to_num(input);
    }

    unsigned int get_margin_right()
    {
        return margin_right.get_num();
    }

    void add_text (text_obj& input)
    {
        input.set_id(text_id++);
        texts.push_back(input);
    }

    void remove_text(std::string position)
    {
        num_p temp;
        temp.str_to_num(position);
        unsigned int idx = temp.get_num();

        if(idx < texts.size())
        {
            texts.erase(texts.begin() + idx);
            for(unsigned int i = idx; i < texts.size(); i++)
            {
                texts[i].shift_left();
            }
        }
    }

    void print_slide()
    {
        std::cout << "from slide\n";
    }

    unsigned int get_text_count()
    {
        return texts.size();
    }

    text_obj get_text(unsigned int index)
    {
        if(index < texts.size())
            return texts[index];
        return text_obj();
    }

    std::vector<text_obj>& get_texts()
    {
        return texts;
    }

private:
    static unsigned int slides_count;
    unsigned int id; //value
    color background_color;
    num_p margin_top;
    num_p margin_bottom;
    num_p margin_left;
    num_p margin_right;

    unsigned int text_id; 
    unsigned int shape_id; 
    unsigned int lines_id; 

    std::vector<text_obj> texts;
};

unsigned int slide::slides_count = 0;