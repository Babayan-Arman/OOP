#pragma once

#include <iostream>
#include <unordered_set>
#include "color.h"

class text
{
public:

    text ()
    {
        mod = "simple";
        font = "ariel";
        allignment = "right";
        text_color.str_to_color("0,0,0,255");
    }

    static bool check_mod(std::string mod_input)
    {
        return mods.find(mod_input) != mods.end();
    }

    static bool check_font(std::string font_input)
    {
        return fonts.find(font_input) != fonts.end();
    }

    static bool check_allignment(std::string allignment_input)
    {
        return allignments.find(allignment_input) != allignments.end();
    }

    void set_value (std::string input)
    {
        value = input;
    }

    void set_mod (std::string input)
    {
        mod = input;
    }

    void set_font (std::string input)
    {
        font  = input;
    }

    void set_color (std::string input)
    {
        text_color.str_to_color(input);
    }

     void set_allignment (std::string input)
    {
        allignment = input;
    }

    std::string get_value ()
    {
        return value;
    }

    std::string get_mod ()
    {
        return  mod;
    }

    std::string get_font ()
    {
        return  font;
    }

    std::string get_allignment ()
    {
        return allignment;
    }

    RGBA get_color()
    {
        return text_color.get_color();
    }
    // for me
    void print_info ()
    {
        std::cout << "font -> " << font
                  << "mod -> " << mod
                  << "allignment -> " << allignment
                  << "value -> " << value << "\n";
        text_color.print_value();
    }
private:
    std::string value;
    color text_color;
    std::string mod;
    std::string font;
    //orentation - in degrees(rotation)
    std::string allignment;
    const static std::unordered_set<std::string> mods;
    const static std::unordered_set<std::string> fonts;
    const static std::unordered_set<std::string> allignments;
};

const std::unordered_set<std::string> text::mods = {"bold", "italic", "underline", "simple"};
const std::unordered_set<std::string> text::fonts = {"ariel", "sylefan", "roboto"};
const std::unordered_set<std::string> text::allignments = {"right", "left", "center", "justify"};