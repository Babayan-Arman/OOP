#pragma once

#include "maker.h"
#include "presentation_io.h"
#include <string>
#include "../application/application.h"

class application;

class maker_save : public maker
{
public:
    maker_save() : filename("") {}

    virtual void make_cmd(std::string value)
    {
        filename = "";

        if(value.empty() || value == "none")
        {
            filename = application::get_instance().get_last_filename();
            if(filename.empty())
                filename = "presentation.json";
        }
        else
        {
            std::string name = value;
            if(name.size() >= 2 && name[0] == '"' && name[name.size()-1] == '"')
            {
                name = name.substr(1, name.size()-2);
            }
            while(!name.empty() && (name[0] == ' ' || name[0] == '\t'))
                name.erase(0, 1);
            while(!name.empty() && (name[name.size()-1] == ' ' || name[name.size()-1] == '\t'))
                name.erase(name.size()-1, 1);

            if(name.empty())
            {
                filename = application::get_instance().get_last_filename();
                if(filename.empty())
                    filename = "presentation.json";
            }
            else
            {
                if(name.find(".json") == std::string::npos)
                    filename = name + ".json";
                else
                    filename = name;
            }
        }

        application::get_instance().set_last_filename(filename);
    }
    virtual void make_opt(std::string opt_name, std::string value)
    {
    }
    product* get_instance()
    {
        std::string final_filename = filename;

        if(final_filename.empty())
        {
            final_filename = application::get_instance().get_last_filename();
        }
        if(final_filename.empty())
        {
            final_filename = "presentation.json";
        }

        filename = final_filename;
        application::get_instance().set_last_filename(final_filename);

        presentation_io::save(application::get_instance().get_presentation(), final_filename);

        return nullptr;
    }
private:
    std::string filename;
};