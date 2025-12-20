#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_remove_slide.h"

class remove_slide_command
{
public:
    static void register_cmd()
    {
        std::vector<std::string> option_names = {};
        std::vector<arg_type> arg_types = {};
        std::vector<parameter> arg_parameter = {};
        Registrator::register_cmd("remove_slide", CAN, NUM_P, option_names, arg_types, arg_parameter);
        std::unique_ptr<maker> remove_slide_ptr = std::make_unique<maker_remove_slide>();
        Registrator::register_maker("remove_slide", std::move(remove_slide_ptr));
    }
private:
};
