#pragma once

#include "maker.h"
#include <iostream>

class maker_help : public maker
{
public:
    virtual void make_cmd(std::string value)
    {
    }

    virtual void make_opt(std::string opt_name, std::string value)
    {
    }

    product* get_instance()
    {
        std::cout << "\n=== Available Commands ===\n\n";

        std::cout << "add_slide [index] [options]\n";
        std::cout << "  Adds a new slide at the specified index (or at the end if index >= slide count)\n";
        std::cout << "  Options:\n";
        std::cout << "    bc <color>     - Background color (e.g., bc red, bc 255,0,0,255)\n";
        std::cout << "    mt <number>   - Margin top\n";
        std::cout << "    mb <number>   - Margin bottom\n";
        std::cout << "    ml <number>   - Margin left\n";
        std::cout << "    mr <number>   - Margin right\n";
        std::cout << "  Example: add_slide 0 bc red mt 10\n\n";

        std::cout << "add_text \"value\" [options]\n";
        std::cout << "  Adds text to the current slide (text value must be in quotes)\n";
        std::cout << "  Options:\n";
        std::cout << "    bc <color>     - Background color\n";
        std::cout << "    tc <color>    - Text color\n";
        std::cout << "    f <font>      - Font (e.g., ariel, times)\n";
        std::cout << "    m <mod>       - Mod (e.g., simple, bold, italic)\n";
        std::cout << "    a <align>     - Alignment (e.g., left, right, center)\n";
        std::cout << "    l <number>    - Length\n";
        std::cout << "    w <number>    - Weight\n";
        std::cout << "    pos <x,y>     - Position (e.g., pos 10,20)\n";
        std::cout << "  Example: add_text \"Hello\" tc blue pos 10,20\n\n";

        std::cout << "remove_slide [index]\n";
        std::cout << "  Removes a slide at the specified index (default: current slide)\n";
        std::cout << "  Example: remove_slide 0\n\n";

        std::cout << "remove_text [index]\n";
        std::cout << "  Removes text at the specified index from current slide (default: last text)\n";
        std::cout << "  Example: remove_text 0\n\n";

        std::cout << "print [index]\n";
        std::cout << "  Prints slide properties (default: all slides, or specify slide index)\n";
        std::cout << "  Example: print 0\n\n";

        std::cout << "undo\n";
        std::cout << "  Undoes the last action\n\n";

        std::cout << "redo\n";
        std::cout << "  Redoes the last undone action\n\n";

        std::cout << "save [name]\n";
        std::cout << "  Saves the presentation to a JSON file (default: uses last filename or presentation.json)\n";
        std::cout << "  Example: save my_presentation\n\n";

        std::cout << "load \"filename\"\n";
        std::cout << "  Loads a presentation from a JSON file (filename must be in quotes)\n";
        std::cout << "  Example: load \"my_presentation.json\"\n\n";

        std::cout << "help\n";
        std::cout << "  Shows this help message\n\n";

        std::cout << "exit\n";
        std::cout << "  Exits the program (asks to save changes)\n\n";

        std::cout << "==========================\n\n";

        return nullptr;
    }
private:
};
