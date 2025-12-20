#pragma once

#include "maker.h"
#include "../application/application.h"

class application;

class maker_undo : public maker
{
public:
    virtual void make_cmd(std::string value)
    {
        application::get_instance().get_history().undo(application::get_instance().get_presentation());
    }
    virtual void make_opt(std::string opt_name, std::string value)
    {
    }

    product* get_instance()
    {
        return nullptr;
    }
private:
};
