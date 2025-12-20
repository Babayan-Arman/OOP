#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_slide.h"

class add_slide_command
{
public:

    static void register_cmd()
    {
        std::vector<std::string> option_names = {"bc","mt","mb","ml","mr"};
        std::vector<arg_type> arg_types = {OPTION,OPTION,OPTION,OPTION,OPTION};
        std::vector<parameter> arg_parameter = {COLOR,NUM_P,NUM_P,NUM_P,NUM_P};
        Registrator::register_cmd("add_slide",CAN,NUM_P,option_names,arg_types,arg_parameter); 
        std::unique_ptr<maker> slide_ptr = std::make_unique<maker_slide>();
        Registrator::register_maker("add_slide",std::move(slide_ptr));
    }

private:
};

