#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_remove_text.h"

class remove_text_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("remove_text", CAN, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> remove_text_ptr = std::make_unique<maker_remove_text>();
        Registrator::register_maker("remove_text", std::move(remove_text_ptr));
    }
private:
};
