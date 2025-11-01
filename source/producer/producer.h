#pragma once

#include "registrator.h"
#include "product.h"


class producer
{
public:
    
    void set_cmd(std::string cmd_name,std::string value)
    {
        this->cmd_name = cmd_name;
        Registrator::maker_set_cmd(cmd_name,value);
    }

    void set_opt(std::string opt_name,std::string value)
    {
        Registrator::maker_set_opt(cmd_name,opt_name,value);
    }

    product* get_product ()
    {
        return Registrator::get_product(cmd_name);
    }

private:
    std::string cmd_name;
};

