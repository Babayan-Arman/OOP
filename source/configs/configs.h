#pragma once

#include "registrator.h"
#include "color.h"
#include "num_p.h"
#include "text.h"
#include "coord.h"
#include "coord2.h"

class cmd_config
{
public:

    cmd_config ()
    {
        opt_names.reserve(10);
        opt_values.reserve(10);
    }

    virtual bool is_valid ()
    {
        return valid;
    }

    virtual void wrong_comand ()
    {
        valid = 0;
    }

    virtual void cmd_name  (std::string name) 
    {
        this->name = name;
    }

    virtual void cmd_value (std::string value)
    {
        this->value = value;
    }

    virtual void opt_name  (std::string name) 
    {
        this->opt_names.push_back(name);
    }

    virtual void opt_value (std::string value) 
    {
        this->opt_values.push_back(value);
    }

    virtual std::string get_cmd()
    {
        return name;
    }

    virtual std::string get_cmd_val()
    {
        return value;
    }

    virtual std::vector<std::string> get_opts()
    {
        return opt_names;
    }

    virtual std::vector<std::string> get_opt_vals()
    {
        return opt_values;
    }
protected:
    bool valid = 1;
    std::string name;
    std::string value;
    std::vector<std::string> opt_names;
    std::vector<std::string> opt_values;
};

