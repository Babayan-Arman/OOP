#pragma once

// #include "comands.h"
#include <unordered_set>
#include <unordered_map>
#include <vector>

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
    TEXT_TYPE, 
    TEXT_DIR,   
    NAME,       
    NONE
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
        for(auto x : opt_names)
            Registrator::names[cmd_name].insert(x);
        Registrator::cmd_types[cmd_name] = cmd_type;
        Registrator::cmd_parameters[cmd_name] = cmd_param;
        for(int x = 0; x < opt_names.size(); x++)
            Registrator::arg_types[cmd_name].insert({opt_names[x],opt_type[x]});
        for(int x = 0; x < opt_names.size(); x++)
            Registrator::arg_parameters[cmd_name].insert({opt_names[x],opt_param[x]});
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
    static  std::unordered_map<std::string, std::unordered_set<std::string>>           names; 
    static  std::unordered_map<std::string,have_args>                                  cmd_types; 
    static  std::unordered_map<std::string,parameter>                                  cmd_parameters; 
    static  std::unordered_map<std::string, std::unordered_map<std::string,arg_type>>  arg_types; 
    static  std::unordered_map<std::string, std::unordered_map<std::string,parameter>> arg_parameters; 
};

std::unordered_map<std::string, std::unordered_set<std::string>>           Registrator::names = {};
std::unordered_map<std::string,have_args>                                  Registrator::cmd_types = {};
std::unordered_map<std::string,parameter>                                  Registrator::cmd_parameters = {};
std::unordered_map<std::string, std::unordered_map<std::string,arg_type>>  Registrator::arg_types = {};
std::unordered_map<std::string, std::unordered_map<std::string,parameter>> Registrator::arg_parameters = {};
