#pragma once

#include "maker.h"
#include "presentation_io.h"
#include <string>
#include "../application/application.h"

class application;

class maker_load : public maker
{
public:
    maker_load() : filename("") {}

    virtual void make_cmd(std::string value)
    {
        filename = value;
    }

    virtual void make_opt(std::string opt_name, std::string value)
    {
    }

    product* get_instance()
    {
        if(!filename.empty())
        {
            presentation_io::load(application::get_instance().get_presentation(), filename);
            application::get_instance().get_history().clear_history();
            application::get_instance().set_last_filename(filename);
        }
        return nullptr;

    }
private:
    std::string filename;
};
