#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_help.h"

class help_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("help", CANT, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> help_ptr = std::make_unique<maker_help>();
        Registrator::register_maker("help", std::move(help_ptr));
    }
private:
};
