#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_load.h"

class load_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("load", MUST, TEXT, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> load_ptr = std::make_unique<maker_load>();
        Registrator::register_maker("load", std::move(load_ptr));
    }
private:
};
