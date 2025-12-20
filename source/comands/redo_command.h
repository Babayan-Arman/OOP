#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_redo.h"

class redo_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("redo", CANT, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> redo_ptr = std::make_unique<maker_redo>();
        Registrator::register_maker("redo", std::move(redo_ptr));
    }
private:
};
