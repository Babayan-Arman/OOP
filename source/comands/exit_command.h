#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_exit.h"

class exit_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("exit", CANT, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> exit_ptr = std::make_unique<maker_exit>();
        Registrator::register_maker("exit", std::move(exit_ptr));
    }
private:
};
