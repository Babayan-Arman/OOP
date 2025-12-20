#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_print.h"

class print_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("print", CAN, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> print_ptr = std::make_unique<maker_print>();
        Registrator::register_maker("print", std::move(print_ptr));
    }
private:
};
