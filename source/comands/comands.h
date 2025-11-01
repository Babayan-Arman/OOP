#pragma once

#include "registrator.h"
#include "maker.h"
#include "maker_slide.h"
#include "maker_text.h"

class add_slide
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

class add_text
{
public:

   
    static void register_cmd()
    {
        std::vector<std::string> option_names = {"bc","tc","f","m","a","l","w","pos"};
        std::vector<parameter> arg_parameter = {COLOR,COLOR,TEXT_FONT,TEXT_MOD,TEXT_ALLIGN,NUM_P,NUM_P,COORD};
        std::vector<arg_type> arg_types = {OPTION,OPTION,OPTION,OPTION,OPTION,OPTION,OPTION,OPTION};
        Registrator::register_cmd("add_text",MUST,TEXT,option_names,arg_types,arg_parameter);
        std::unique_ptr<maker> text_ptr = std::make_unique<maker_text>();
        Registrator::register_maker("add_text",std::move(text_ptr));
    }
 
private:
    
};

