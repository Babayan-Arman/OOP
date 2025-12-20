#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_undo.h"

class undo_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("undo", CANT, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> undo_ptr = std::make_unique<maker_undo>();
        Registrator::register_maker("undo", std::move(undo_ptr));
    }
private:
};
