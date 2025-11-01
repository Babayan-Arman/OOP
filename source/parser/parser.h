#pragma once

#include "tokenizer.h"
#include "registrator.h"
#include "configs.h"



cmd_config parser (std::istream& input)
{
    cmd_config temp_cnfg;
    token temp = tokenizer(input);
    std::string comand;
    if(temp.type != WORD)
    {
        temp_cnfg.wrong_comand();
        return temp_cnfg;
    }
    else
    {
        if(Registrator::find_comand(temp.value))
        {
            std::cout << "comand = " << temp.value << "\n";

            temp_cnfg.cmd_name(temp.value);
            comand = temp_cnfg.get_cmd();

            have_args cmd_type = Registrator::get_comand_type(comand);
           
            if(cmd_type == MUST) 
            {
                std::cout << "comand type = MUST \n";
                parameter cmd_param = Registrator::get_comand_parameter_type(comand);
                std::cout << "comand param type =" << cmd_param << "\n";
                temp = tokenizer(input);
                if(Registrator::find_option(comand,temp.value)) 
                {
                    temp_cnfg.wrong_comand();
                    return temp_cnfg;
                }
                switch (cmd_param)
                {
                case NUM_P:
                    if(temp.type != NUM)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else 
                    {
                        std::cout << "comand value =" << temp.value << "\n";
                        temp_cnfg.cmd_value(temp.value);
                    }
                    temp = tokenizer(input);
                    break;


                case COORD:
                    if(temp.type != NUM)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else 
                    {
                        std::string temp_coord = "";

                        std::cout << "comand value =" << temp.value  << "\t";

                        temp_coord += temp.value;
                        temp_coord.push_back(',');
                        
                        temp = tokenizer(input);
                        if(temp.type != NUM)
                        {
                            temp_cnfg.wrong_comand();
                            return temp_cnfg;
                        }
                        else
                        {
                            std::cout << temp.value << "\n";

                            temp_coord += temp.value;
                            temp_cnfg.cmd_value(temp_coord);
                        }
                        std::cout << "\n";
                    }
                    temp = tokenizer(input);
                    break;

                case COORD2:
                    if(temp.type != NUM)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else 
                    {
                        std::string temp_coord = "";

                        std::cout << "comand value =" << temp.value  << "\t";

                        temp_coord += temp.value;
                        temp_coord.push_back(',');
                        
                        for(int i =0; i < 2; i++)
                        {
                            temp = tokenizer(input);
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout << temp.value << "\t";

                                temp_coord += temp.value;
                                temp_coord.push_back(',');
                               
                            }
                        }

                        temp = tokenizer(input);
                        if(temp.type != NUM)
                        {
                            temp_cnfg.wrong_comand();
                            return temp_cnfg;
                        }
                        else
                        {
                            std::cout << temp.value << "\n";

                            temp_coord += temp.value;
                            temp_cnfg.cmd_value(temp_coord);
                        }
                        std::cout << "\n";
                    }
                    temp = tokenizer(input);
                    break;

                case COLOR:
                    if(temp.type == WORD)
                    {
                        std::cout << "chek_map\n";
                        if(!color::check_color_name(temp.value))
                        {
                            temp_cnfg.wrong_comand();
                            std::cout <<"sorry but i dont know about that color!\n";
                            return temp_cnfg;
                        }
                        else
                        {
                            temp_cnfg.cmd_value(temp.value);
                            temp = tokenizer(input);
                        }                       
                    }
                    else
                    { 
                        if(temp.type != NUM)
                        {
                            temp_cnfg.wrong_comand();
                            return temp_cnfg;
                        }
                        else 
                        {
                            if(!color::check_num(temp.value))
                            {
                                temp_cnfg.wrong_comand();
                                std::cout <<"number must be in {0->255}!\n";
                                return temp_cnfg;
                            }
                            std::string temp_coord = "";

                            std::cout << "comand value =" << temp.value  << "  ";

                            temp_coord += temp.value;
                            temp_coord.push_back(',');

                            temp = tokenizer(input);

                            if(!color::check_num(temp.value))
                            {
                                temp_cnfg.wrong_comand();
                                std::cout <<"number must be in {0->255}!\n";
                                return temp_cnfg;
                            }
                            

                            std::cout << temp.value  << "  ";

                            temp_coord += temp.value;
                            temp_coord.push_back(',');
                            
                            temp = tokenizer(input);

                            if(!color::check_num(temp.value))
                            {
                                temp_cnfg.wrong_comand();
                                std::cout <<"number must be in {0->255}!\n";
                                return temp_cnfg;
                            }
                           

                            std::cout << temp.value  << "  ";

                            temp_coord += temp.value;

                            temp = tokenizer(input);
                            if(temp.type == NUM)
                            {
                                temp_coord.push_back(',');
                                if(!color::check_num(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    std::cout <<"number must be in {0->255}!\n";
                                    return temp_cnfg;
                                }
                                std::cout << temp.value  << "  ";
                                temp_coord += temp.value;
                                temp_cnfg.cmd_value(temp.value);
                                temp = tokenizer(input);
                            }
                            else if(temp.type == STR)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            std::cout << "\n";
                        }
                    }
                    break;

                case TEXT:
                    if(temp.type != STR)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else
                    {
                        std::cout << "text " << temp.value << ":\n";
                        temp_cnfg.cmd_value(temp.value);
                    }
                    temp = tokenizer(input);
                    break;

                case TEXT_FONT:
                    if(temp.type != WORD)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else
                    {
                        if(!text::check_font(temp.value))
                        {
                            temp_cnfg.wrong_comand();
                            return temp_cnfg;
                        }
                        std::cout << "text font " << temp.value << ":\n";
                        temp_cnfg.cmd_value(temp.value);
                    }
                    temp = tokenizer(input);
                    break;

                case TEXT_ALLIGN:
                    if(temp.type != WORD)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else
                    {
                        if(!text::check_allignment(temp.value))
                        {
                            temp_cnfg.wrong_comand();
                            return temp_cnfg;
                        }
                        std::cout << "text allignment " << temp.value << ":\n";
                        temp_cnfg.cmd_value(temp.value);
                    }
                    temp = tokenizer(input);
                    break;  
                    
                case TEXT_MOD:
                    if(temp.type != WORD)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else
                    {
                        if(!text::check_mod(temp.value))
                        {
                            temp_cnfg.wrong_comand();
                            return temp_cnfg;
                        }
                        std::cout << "text mod " << temp.value << ":\n";
                        temp_cnfg.cmd_value(temp.value);
                    }
                    temp = tokenizer(input);
                    break;   

                case SHAPE_NAME:
                    if(temp.type != WORD)
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    else
                    {
                        std::cout<< "SHAPE_NAME " << temp.value << ":\n";
                        temp_cnfg.cmd_value(temp.value);
                    }
                    temp = tokenizer(input);
                    break;
    
                default:
                    temp = tokenizer(input);
                    break;
                }
               
            }
            else if(cmd_type == CANT) 
            {
                std::cout << "comand type = CANT \n";
                temp = tokenizer(input);
                if(!Registrator::find_option(comand,temp.value)) 
                {
                    temp_cnfg.wrong_comand();
                    return temp_cnfg;
                }
                temp_cnfg.cmd_value("none");
            }
            else 
            {
                std::cout << "comand type = CAN \n";
                parameter cmd_param = Registrator::get_comand_parameter_type(comand);
                std::cout << "comand param type =" << cmd_param << "\n";
                temp = tokenizer(input);
                if(!Registrator::find_option(comand,temp.value) && temp.value != "\n") 
                {
                    switch (cmd_param)
                    {
                        case NUM_P:
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else 
                            {
                                std::cout << "comand value =" << temp.value << "\n";
                                temp_cnfg.cmd_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;


                        case COORD:
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else 
                            {
                                std::string temp_coord = "";

                                std::cout << "comand value =" << temp.value  << "\t";

                                temp_coord += temp.value;
                                temp_coord.push_back(',');
                                
                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                else
                                {
                                    std::cout << temp.value << "\n";

                                    temp_coord += temp.value;
                                    temp_cnfg.cmd_value(temp_coord);
                                }
                                std::cout << "\n";
                            }
                            temp = tokenizer(input);
                            break;

                        case COORD2:
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else 
                            {
                                std::string temp_coord = "";

                                std::cout << "comand value =" << temp.value  << "\t";

                                temp_coord += temp.value;
                                temp_coord.push_back(',');
                                
                                for(int i =0; i < 2; i++)
                                {
                                    temp = tokenizer(input);
                                    if(temp.type != NUM)
                                    {
                                        temp_cnfg.wrong_comand();
                                        return temp_cnfg;
                                    }
                                    else
                                    {
                                        std::cout << temp.value << "\t";

                                        temp_coord += temp.value;
                                        temp_coord.push_back(',');
                                    
                                    }
                                }

                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                else
                                {
                                    std::cout << temp.value << "\n";

                                    temp_coord += temp.value;
                                    temp_cnfg.cmd_value(temp_coord);
                                }
                                std::cout << "\n";
                            }
                            temp = tokenizer(input);
                            break;

                        case COLOR:
                            if(temp.type == WORD)
                            {
                                std::cout << "chek_map\n";
                                if(!color::check_color_name(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    std::cout <<"sorry but i dont know about that color!\n";
                                    return temp_cnfg;
                                }
                                else
                                {
                                    temp_cnfg.cmd_value(temp.value);
                                    temp = tokenizer(input);
                                }                       
                            }
                            else
                            { 
                                if(temp.type != NUM)
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                else 
                                {
                                    if(!color::check_num(temp.value))
                                    {
                                        temp_cnfg.wrong_comand();
                                        std::cout <<"number must be in {0->255}!\n";
                                        return temp_cnfg;
                                    }
                                    std::string temp_coord = "";

                                    std::cout << "comand value =" << temp.value  << "  ";

                                    temp_coord += temp.value;
                                    temp_coord.push_back(',');

                                    temp = tokenizer(input);

                                    if(!color::check_num(temp.value))
                                    {
                                        temp_cnfg.wrong_comand();
                                        std::cout <<"number must be in {0->255}!\n";
                                        return temp_cnfg;
                                    }
                                    

                                    std::cout << temp.value  << "  ";

                                    temp_coord += temp.value;
                                    temp_coord.push_back(',');
                                    
                                    temp = tokenizer(input);

                                    if(!color::check_num(temp.value))
                                    {
                                        temp_cnfg.wrong_comand();
                                        std::cout <<"number must be in {0->255}!\n";
                                        return temp_cnfg;
                                    }
                                

                                    std::cout << temp.value  << "  ";

                                    temp_coord += temp.value;

                                    temp = tokenizer(input);
                                    if(temp.type == NUM)
                                    {
                                        temp_coord.push_back(',');
                                        if(!color::check_num(temp.value))
                                        {
                                            temp_cnfg.wrong_comand();
                                            std::cout <<"number must be in {0->255}!\n";
                                            return temp_cnfg;
                                        }
                                        std::cout << temp.value  << "  ";
                                        temp_coord += temp.value;
                                        temp_cnfg.cmd_value(temp.value);
                                        temp = tokenizer(input);
                                    }
                                    else if(temp.type == STR)
                                    {
                                        temp_cnfg.wrong_comand();
                                        return temp_cnfg;
                                    }
                                    std::cout << "\n";
                                }
                            }
                            break;

                        case TEXT:
                            if(temp.type != STR)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout << "text " << temp.value << ":\n";
                                temp_cnfg.cmd_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;

                        case TEXT_FONT:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                if(!text::check_font(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                std::cout << "text font " << temp.value << ":\n";
                                temp_cnfg.cmd_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;

                        case TEXT_ALLIGN:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                if(!text::check_allignment(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                std::cout << "text allignment " << temp.value << ":\n";
                                temp_cnfg.cmd_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;  
                            
                        case TEXT_MOD:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                if(!text::check_mod(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                std::cout << "text mod " << temp.value << ":\n";
                                temp_cnfg.cmd_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;      


                        case SHAPE_NAME:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout<< "SHAPE_NAME " << temp.value << ":\n";
                                temp_cnfg.cmd_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;

                        default:
                            temp = tokenizer(input);
                            break;
                        }
                }
                else
                {
                    temp_cnfg.cmd_value("none");
                }
            }

            arg_type opt_type;
            parameter opt_param;
            while(temp.value != "\n")
            {   
                std::cout << "\toption part\n\n";
                if(!Registrator::find_option(comand,temp.value)) 
                {
                    temp_cnfg.wrong_comand();
                    return temp_cnfg;
                }

                std::cout << "option = " << temp.value << "\n";
                temp_cnfg.opt_name(temp.value);

                opt_type = Registrator::get_option_type(comand,temp.value);
                if(opt_type == OPTION)
                {
                    std::cout << "option type = OPTION \n";
                    parameter opt_param = Registrator::get_option_parameter(comand,temp.value);
                    std::cout << "temp " << temp.value << " param " << opt_param << "\n";
                    std::cout << "option param type =" << opt_param << "\n";
                    temp = tokenizer(input);
                    if(Registrator::find_comand(temp.value) || Registrator::find_option(comand,temp.value))
                    {
                        temp_cnfg.wrong_comand();
                        return temp_cnfg;
                    }
                    switch (opt_param)
                    {
                        case NUM_P:
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout << "option value = " << temp.value << "\n";
                                temp_cnfg.opt_value(temp.value);
                            } 
                            temp = tokenizer(input);
                            break;


                        case COORD:
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else 
                            {
                                std::string temp_coord = "";

                                std::cout << "option value = " << temp.value  << "\t";

                                temp_coord += temp.value;
                                temp_coord.push_back(',');

                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                else 
                                {
                                    std::cout << temp.value << "\n";
                                    temp_coord += temp.value;
                                    temp_cnfg.opt_value(temp_coord);
                                }
                                std::cout << "\n";
                            }
                            temp = tokenizer(input);
                            break;

                        case COORD2:
                            if(temp.type != NUM)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else 
                            {
                                std::string temp_coord = "";

                                std::cout << "option value = " << temp.value  << "\t";

                                temp_coord += temp.value;
                                temp_coord.push_back(',');

                                for(int i =0; i < 2; i++)
                                {
                                    temp = tokenizer(input);
                                    if(temp.type != NUM)
                                    {
                                        temp_cnfg.wrong_comand();
                                        return temp_cnfg;
                                    }
                                    else
                                    {
                                        std::cout << temp.value << "\t";

                                        temp_coord += temp.value;
                                        temp_coord.push_back(',');
                                    
                                    }
                                }

                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                else
                                {
                                    std::cout << temp.value << "\n";

                                    temp_coord += temp.value;
                                    temp_cnfg.opt_value(temp_coord);
                                }
                                std::cout << "\n";
                            }
                            temp = tokenizer(input);
                            break;

                        case COLOR:
                            if(temp.type == WORD)
                            {
                                std::cout << "chek_map\n";
                                if(!color::check_color_name(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    std::cout <<"sorry but i dont know about that color!\n";
                                    return temp_cnfg;
                                }
                                else
                                {
                                    temp_cnfg.opt_value(temp.value);
                                    temp = tokenizer(input);
                                }                       
                            }
                            else
                            { 
                                if(temp.type != NUM)
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                else 
                                {
                                    if(!color::check_num(temp.value))
                                    {
                                        temp_cnfg.wrong_comand();
                                        std::cout <<"number must be in {0->255}!\n";
                                        return temp_cnfg;
                                    }
                                    std::string temp_coord = "";

                                    std::cout << "comand value =" << temp.value  << "  ";

                                    temp_coord += temp.value;
                                    temp_coord.push_back(',');

                                    temp = tokenizer(input);

                                    if(!color::check_num(temp.value))
                                    {
                                        temp_cnfg.wrong_comand();
                                        std::cout <<"number must be in {0->255}!\n";
                                        return temp_cnfg;
                                    }
                                    

                                    std::cout << temp.value  << "  ";

                                    temp_coord += temp.value;
                                    temp_coord.push_back(',');
                                    
                                    temp = tokenizer(input);

                                    if(!color::check_num(temp.value))
                                    {
                                        temp_cnfg.wrong_comand();
                                        std::cout <<"number must be in {0->255}!\n";
                                        return temp_cnfg;
                                    }
                                

                                    std::cout << temp.value  << "  ";

                                    temp_coord += temp.value;

                                    temp = tokenizer(input);
                                    if(temp.type == NUM)
                                    {
                                        temp_coord.push_back(',');
                                        if(!color::check_num(temp.value))
                                        {
                                            temp_cnfg.wrong_comand();
                                            std::cout <<"number must be in {0->255}!\n";
                                            return temp_cnfg;
                                        }
                                        std::cout << temp.value  << "  ";
                                        temp_coord += temp.value;
                                        temp_cnfg.opt_value(temp_coord);
                                        temp = tokenizer(input);
                                    }
                                    else if(temp.type == STR)
                                    {
                                        temp_cnfg.wrong_comand();
                                        return temp_cnfg;
                                    }
                                    else
                                    {
                                        temp_cnfg.opt_value(temp_coord);
                                    }
                                    std::cout << "\n";
                                }
                            }
                            break;

                        case TEXT:
                            if(temp.type != STR)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout << "text " << temp.value << ":\n";
                                temp_cnfg.opt_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;

                        case TEXT_FONT:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout << "&& " << temp.value <<"\n";
                                if(!text::check_font(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                std::cout << "text font " << temp.value << ":\n";
                                temp_cnfg.opt_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;

                        case TEXT_ALLIGN:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                if(!text::check_allignment(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                std::cout << "text allignment " << temp.value << ":\n";
                                temp_cnfg.opt_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;  
                            
                        case TEXT_MOD:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                if(!text::check_mod(temp.value))
                                {
                                    temp_cnfg.wrong_comand();
                                    return temp_cnfg;
                                }
                                std::cout << "text mod " << temp.value << ":\n";
                                temp_cnfg.opt_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;   


                        case SHAPE_NAME:
                            if(temp.type != WORD)
                            {
                                temp_cnfg.wrong_comand();
                                return temp_cnfg;
                            }
                            else
                            {
                                std::cout<< "SHAPE_NAME " << temp.value << ":\n";
                                temp_cnfg.opt_value(temp.value);
                            }
                            temp = tokenizer(input);
                            break;

                        default:
                            temp = tokenizer(input);
                            break;
                    }
                
                }
                else
                {
                    std::cout << "option type = FLAG \n";
                    std::cout << "option param type = NONE" << "\n";
                    temp_cnfg.opt_value("none");
                    temp = tokenizer(input);
                }
            }
        }
        else 
        {
            temp_cnfg.wrong_comand();
            return temp_cnfg;
        }
    }
    
    return temp_cnfg;
}
