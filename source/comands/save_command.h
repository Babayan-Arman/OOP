#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_save.h"

class save_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("save", CAN, TEXT, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> save_ptr = std::make_unique<maker_save>();
        Registrator::register_maker("save", std::move(save_ptr));
    }
private:
};
