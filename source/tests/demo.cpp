#include "application.h"
#include "parser.h"
#include "producer.h"
#include "configs.h"
#include "add_slide_command.h"
#include "add_text_command.h"
#include "undo_command.h"
#include "redo_command.h"
#include "save_command.h"
#include "load_command.h"
#include "exit_command.h"
#include "remove_slide_command.h"
#include "remove_text_command.h"
#include "print_command.h"
#include "help_command.h"
#include "maker_exit.h"
#include "presentation_printer.h"
#include "../history/action_add_slide.h"
#include "../history/action_add_text.h"
#include <iostream>
#include <vector>
#include <string>
#include <memory>

std::unique_ptr<slide> clone_slide(slide* src)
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

int main()
{
    std::cout << "========================================\n";
    std::cout << "   Presentation Management System\n";
    std::cout << "========================================\n";
    std::cout << "Type 'help' to see available commands\n";
    std::cout << "========================================\n\n";

    add_slide_command::register_cmd();
    add_text_command::register_cmd();
    undo_command::register_cmd();
    redo_command::register_cmd();
    save_command::register_cmd();
    load_command::register_cmd();
    exit_command::register_cmd();
    remove_slide_command::register_cmd();
    remove_text_command::register_cmd();
    print_command::register_cmd();
    help_command::register_cmd();

    application& app = application::get_instance();
    presentation& pres = app.get_presentation();
    history& hist = app.get_history();

    producer prdcer;
    cmd_config cnfg;
    std::vector<std::string> temp1, temp2;

    while(!std::cin.eof() && std::cin.good())
    {
        cnfg = parser(std::cin);

        if(!cnfg.is_valid())
        {
            if(std::cin.eof())
                break;
            if(std::cin.fail())
            {
                std::cin.clear();
                std::string dummy;
                std::getline(std::cin, dummy);
                std::cout << "Invalid command format. Please check syntax.\n";
                continue;
            }
            std::cout << "Invalid command\n";
            continue;
        }

        std::string cmd = cnfg.get_cmd();

        if(cmd == "load")
        {
            std::string filename_to_load = cnfg.get_cmd_val();
            if(filename_to_load.size() >= 2 && filename_to_load[0] == '"' && filename_to_load[filename_to_load.size()-1] == '"')
            {
                filename_to_load = filename_to_load.substr(1, filename_to_load.size()-2);
            }

            if(filename_to_load == "none" || filename_to_load.empty())
            {
                std::cout << "Load command requires a filename in quotes. Example: load \"my_presentation.json\"\n";
                presentation_printer::print_properties(pres);
                continue;
            }
            prdcer.set_cmd(cmd, filename_to_load);
            prdcer.get_product();
            std::cout << "Executed load from " << filename_to_load << "\n";
        }
        else
        {
            prdcer.set_cmd(cmd, cnfg.get_cmd_val());
            temp1 = cnfg.get_opts();
            temp2 = cnfg.get_opt_vals();
            for(unsigned int i = 0; i < temp1.size(); i++)
            {
                prdcer.set_opt(temp1[i], temp2[i]);
            }
        }

        if(cmd == "add_slide")
        {
            slide* s = dynamic_cast<slide*>(prdcer.get_product());
            if(s)
            {
                std::unique_ptr<slide> slide_copy = clone_slide(s);
                unsigned int requested_index = s->get_current();
                unsigned int max_valid_index = pres.get_slide_count();

                if(requested_index > max_valid_index)
                {
                    std::cout << "Invalid slide index: " << requested_index << "\n";
                    std::cout << "Current presentation has " << pres.get_slide_count() << " slide(s) (indices 0-" << (pres.get_slide_count() > 0 ? pres.get_slide_count() - 1 : 0) << ").\n";
                    std::cout << "You can only add a slide at index " << max_valid_index << " (as the next slide).\n";
                    continue;
                }

                unsigned int index = requested_index;
                if(index >= pres.get_slide_count())
                {
                    index = pres.get_slide_count();
                }

                std::unique_ptr<slide> action_slide = clone_slide(s);
                pres.add_slide(std::move(slide_copy), index);
                hist.push_action(std::make_unique<action_add_slide>(std::move(action_slide), index));

                std::cout << "Added slide at index " << index << "\n";
            }
        }
        else if(cmd == "add_text")
        {
            text_obj* t = dynamic_cast<text_obj*>(prdcer.get_product());
            if(t)
            {
                slide* current_slide = pres.get_current_slide();
                if(!current_slide)
                {
                    std::cout << "No current slide. Add a slide first.\n";
                }
                else
                {
                    unsigned int slide_idx = pres.get_current_index();
                    unsigned int text_count_before = current_slide->get_text_count();
                    text_obj text_copy = *t;

                    current_slide->add_text(text_copy);
                    unsigned int assigned_id = text_count_before;

                    hist.push_action(std::make_unique<action_add_text>(t, slide_idx, assigned_id));

                    std::cout << "Added text to current slide\n";
                }
            }
        }
        else if(cmd == "undo" || cmd == "redo")
        {
            prdcer.get_product();
            std::cout << "Executed " << cmd << "\n";
        }
        else if(cmd == "save")
        {
            prdcer.get_product();
        }
        else if(cmd == "remove_slide" || cmd == "remove_text" || cmd == "print" || cmd == "help")
        {
            prdcer.get_product();
        }
        else if(cmd == "exit")
        {
            prdcer.get_product();
            if(maker_exit::get_should_exit())
            {
                break;
            }
        }
    }

    return 0;
}
