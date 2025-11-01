#pragma once

#include "product.h"
#include <iostream>

class maker
{
public: 
    virtual void make_cmd(std::string value) = 0; 
    virtual void make_opt(std::string opt_name, std::string value) = 0; 
    virtual product* get_instance() = 0;
};

