#pragma once

#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <memory>
#include "maker.h"

enum have_args
{
    MUST,
    CANT,
    CAN
};

enum arg_type
{
    FLAG,
    OPTION
};

enum parameter 
{
    NUM_P,      
    COORD,      
    COORD2,     
    COLOR,      
    TEXT,       
    TEXT_FONT, 
    TEXT_MOD,
    TEXT_ALLIGN,   
    SHAPE_NAME       
};

class Registrator
{
public:
    Registrator() {}

    static void print_Comands ()
    {
        for(auto x : Registrator::names)
        {
            std::cout << x.first << "\t{";
            for(auto y : x.second)
            {
                std::cout << y << " ";
            }
            std::cout << "} \n\n\n";
        }

        for(auto x : Registrator::cmd_types)
        {
            std::cout << x.first << "\t{" << x.second << "} \n\n\n";
        }

        for(auto x : Registrator::arg_types)
        {
            std::cout << x.first << "\t{";
            for(auto y : x.second)
            {
                std::cout << y.first << " :: " << y.second << " ";
            }
            std::cout << "} \n\n\n";
        }

        for(auto x : Registrator::arg_parameters)
        {
            std::cout << x.first << "\t{";
            for(auto y : x.second)
            {
                std::cout << y.first << " :: " << y.second << " ";
            }
            std::cout << "} \n\n\n";
        }

    } 

    static void register_cmd (std::string cmd_name,have_args cmd_type,parameter cmd_param,std::vector<std::string> opt_names,std::vector<arg_type> opt_type,std::vector<parameter> opt_param)
    {
        Registrator::names[cmd_name];
        for(auto x : opt_names)
            Registrator::names[cmd_name].insert(x);
        Registrator::cmd_types[cmd_name] = cmd_type;
        Registrator::cmd_parameters[cmd_name] = cmd_param;
        for(int x = 0; x < opt_names.size(); x++)
            Registrator::arg_types[cmd_name].insert({opt_names[x],opt_type[x]});
        for(int x = 0; x < opt_names.size(); x++)
            Registrator::arg_parameters[cmd_name].insert({opt_names[x],opt_param[x]});
    }

    static void register_maker (const std::string& cmd_name, std::unique_ptr<maker> cmd_maker)
    {
        cmd_makers[cmd_name] = std::move(cmd_maker);
    } 

    static void maker_set_cmd(const std::string& cmd_name,const std::string& value)
    {
        if(cmd_makers.find(cmd_name) != cmd_makers.end() && cmd_makers[cmd_name] != nullptr)
        {
            cmd_makers[cmd_name]->make_cmd(value);
        }
    }

    static void maker_set_opt(const std::string& cmd_name,const std::string& opt_name, std::string& value)
    {
        cmd_makers[cmd_name]->make_opt(opt_name,value);
    }

    static product* get_product (const std::string& cmd_name)
    {
        if(cmd_makers.find(cmd_name) != cmd_makers.end() && cmd_makers[cmd_name] != nullptr)
        {
            return cmd_makers[cmd_name]->get_instance();
        }
        return nullptr;
    }

    static bool find_comand(std::string token) 
    {
        return names.find(token) != names.end();
    }

    static const have_args& get_comand_type(std::string cmd) 
    {
        return cmd_types[cmd];
    }

    static const parameter& get_comand_parameter_type(std::string cmd) 
    {
        return cmd_parameters[cmd];
    }

    static bool find_option(std::string cmd,std::string token) 
    {
        return names[cmd].find(token) != names[cmd].end();
    }

    static const arg_type& get_option_type(std::string cmd,std::string option)
    {
        return arg_types[cmd][option];
    }

     static const parameter& get_option_parameter(std::string cmd,std::string option) 
    {
        return arg_parameters[cmd][option];
    }

    ~Registrator() {}
private:
    static  std::unordered_map<std::string, std::unordered_set<std::string>> names; 
    static  std::unordered_map<std::string,have_args> cmd_types; 
    static  std::unordered_map<std::string,parameter> cmd_parameters; 
    static  std::unordered_map<std::string, std::unordered_map<std::string,arg_type>> arg_types; 
    static  std::unordered_map<std::string, std::unordered_map<std::string,parameter>> arg_parameters; 
    static  std::unordered_map<std::string, std::unique_ptr<maker>> cmd_makers;
};

std::unordered_map<std::string, std::unordered_set<std::string>> Registrator::names = {};
std::unordered_map<std::string,have_args> Registrator::cmd_types = {};
std::unordered_map<std::string,parameter> Registrator::cmd_parameters = {};
std::unordered_map<std::string, std::unordered_map<std::string,arg_type>> Registrator::arg_types = {};
std::unordered_map<std::string, std::unordered_map<std::string,parameter>> Registrator::arg_parameters = {};
std::unordered_map<std::string, std::unique_ptr<maker>> Registrator::cmd_makers = {};