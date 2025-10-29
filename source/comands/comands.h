#pragma once

#include <iostream>

#include "registrator.h"

class add_slide
{
public:

   
    static void register_cmd()
    {
        std::vector<std::string> option_names = {"bc","pos","mt","mb","ml","mr"};
        std::vector<arg_type> arg_types = {OPTION,OPTION,OPTION,OPTION,OPTION,OPTION};
        std::vector<parameter> arg_parameter = {COLOR,NUM_P,NUM_P,NUM_P,NUM_P,NUM_P};
        Registrator::register_cmd("add_slide",CAN,NUM_P,option_names,arg_types,arg_parameter); 
    }


private:
};

class add_text
{
public:

   
    static void register_cmd()
    {
        std::vector<std::string> option_names = {"bc","pos","f","s","m","l","w","c"};
        std::vector<arg_type> arg_types = {OPTION,OPTION,OPTION,OPTION,OPTION,OPTION,OPTION,OPTION};
        std::vector<parameter> arg_parameter = {COLOR,TEXT_DIR,TEXT_TYPE,NUM_P,TEXT_TYPE,NUM_P,NUM_P,COLOR};
        Registrator::register_cmd("add_text",MUST,TEXT,option_names,arg_types,arg_parameter);
    }
 
private:
 
};

