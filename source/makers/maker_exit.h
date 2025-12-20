#pragma once

#include "maker.h"
#include <iostream>
#include <string>
#include "../application/application.h"
#include "../presentation/presentation_io.h"

class application;

class maker_exit : public maker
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
        std::string response;
        std::cout << "Do you want to save all changes? (yes/no): ";
        std::cin >> response;

        if(response == "yes" || response == "y" || response == "Y")
        {
            std::string filename = application::get_instance().get_last_filename();
            if(filename.empty())
                filename = "presentation.json";
            presentation_io::save(application::get_instance().get_presentation(), filename);
        }

        should_exit = true;
        return nullptr;
    }

    static bool get_should_exit()
    {
        return should_exit;
    }

    static void reset_should_exit()
    {
        should_exit = false;
    }

private:
    static bool should_exit;
};

bool maker_exit::should_exit = false;
