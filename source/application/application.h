#pragma once

#include "presentation.h"
#include "history.h"
#include <string>

class application
{
public:
    static application& get_instance()
    {
        static application instance;
        return instance;
    }

    presentation& get_presentation()
    {
        return pres;
    }

    history& get_history()
    {
        return hist;
    }

    std::string get_last_filename()
    {
        return last_filename;
    }

    void set_last_filename(const std::string& filename)
    {
        last_filename = filename;
    }

private:
    application() : last_filename("presentation.json") {}
    presentation pres;
    history hist;
    std::string last_filename;
};
