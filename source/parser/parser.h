#pragma once

#include "tokenizer.h"
#include "registrator.h"



bool parser (std::istream& input)
{
    bool pass = 0;
    token temp = tokenizer(input);
    std::string comand;
    if(temp.type != WORD)
        return pass;
    else
    {
        //if(Registrator::get_names().find(temp.value) != Registrator::get_names().end())
        if(Registrator::find_comand(temp.value))
        {
            std::cout << "comand = " << temp.value << "\n";
            comand = temp.value;
            have_args cmd_type = Registrator::get_comand_type(comand);
           

            if(cmd_type == MUST) // MUST have argument
            {
                std::cout << "comand type = MUST \n";
                parameter cmd_param = Registrator::get_comand_parameter_type(comand);
                std::cout << "comand param type =" << cmd_param << "\n";
                temp = tokenizer(input);
                if(Registrator::find_option(comand,temp.value)) 
                    return pass;
                switch (cmd_param)
                {
                case NUM_P:
                    if(temp.type != NUM)
                        return pass;
                    else 
                        std::cout << "comand value =" << temp.value << "\n";
                    break;


                case COORD:
                    if(temp.type != NUM)
                        return pass;
                    else 
                        std::cout << "comand value =" << temp.value  << "\t";
                        temp = tokenizer(input);
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << temp.value << "\n";
                        
                    break;

                case COORD2:
                    if(temp.type != NUM)
                        return pass;
                    else 
                        std::cout << "comand value =" << temp.value  << "\t";
                        for(int i =0; i < 3; i++)
                        {
                            temp = tokenizer(input);
                            if(temp.type != NUM)
                                return pass;
                            else 
                                std::cout << temp.value << "\t";
                        }
                        std::cout << "\n";
                    break;

                case COLOR:
                    if(temp.type == WORD)
                        std::cout << "chek_map\n";
                    else
                    { 
                        if(temp.type != NUM)
                            return pass;
                        else 
                            //check vor tver@ 0->255i mej en
                            std::cout << "comand value =" << temp.value  << "\t";
                            for(int i =0; i < 3; i++)
                            {
                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                    return pass;
                                else 
                                    std::cout << temp.value << "\t";
                            }
                            std::cout << "\n";
                        }
                    break;

                case TEXT:
                    if(temp.type != STR)
                        return pass;
                    else
                        std::cout << "text " << temp.value << ":\n";
                    break;

                case TEXT_TYPE:
                    if(temp.type != WORD)
                        return pass;
                    else
                        std::cout << "text type " << temp.value << ":\n";
                    break;

                case TEXT_DIR:
                    if(temp.type != WORD)
                        return pass;
                    else
                        std::cout << "text dir " << temp.value << ":\n";
                    break;

                case NAME:
                    if(temp.type != WORD)
                        return pass;
                    else
                        std::cout<< "name " << temp.value << ":\n";
                    break;

                case NONE:
                    break;
    
                default:
                    break;
                }
                //stugeluya hramani parametri type@ u kaxvac dranic tokennera qashelu stugi 
                temp = tokenizer(input);
            }
            else if(cmd_type == CANT) // CANT have argument
            {
                std::cout << "comand type = CANT \n";
                temp = tokenizer(input);
                if(!Registrator::find_option(comand,temp.value)) 
                    return pass;
                // tokennera qashelu stugi optiona te che heto sksi optionneri parametreri  typer@ stugi u eli tokenner qashi 
            }
            else // CAN have argument(kara chlini el)
            {
                std::cout << "comand type = CAN \n";
                parameter cmd_param = Registrator::get_comand_parameter_type(comand);
                std::cout << "comand param type =" << cmd_param << "\n";
                temp = tokenizer(input);
                // std::cout << temp.value << " : " << temp.type << "\n"; 
                if(!Registrator::find_option(comand,temp.value) && temp.value != "\n") 
                {
                    // std::cout << "in\n\n";
                    switch (cmd_param)
                    {
                    case NUM_P:
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << "comand value =" << temp.value << "\n";
                        break;


                    case COORD:
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << "comand value =" << temp.value  << "\t";
                            temp = tokenizer(input);
                            if(temp.type != NUM)
                                return pass;
                            else 
                                std::cout << temp.value << "\n";
                            
                        break;

                    case COORD2:
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << "comand value =" << temp.value  << "\t";
                            for(int i =0; i < 3; i++)
                            {
                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                    return pass;
                                else 
                                    std::cout << temp.value << "\t";
                            }
                            std::cout << "\n";
                        break;

                    case COLOR:
                        if(temp.type == WORD)
                            std::cout << "chek_map\n";
                        else
                        { 
                            if(temp.type != NUM)
                                return pass;
                            else 
                                //check vor tver@ 0->255i mej en
                                std::cout << "comand value =" << temp.value  << "\t";
                                for(int i =0; i < 3; i++)
                                {
                                    temp = tokenizer(input);
                                    if(temp.type != NUM)
                                        return pass;
                                    else 
                                        std::cout << temp.value << "\t";
                                }
                                std::cout << "\n";
                            }
                        break;

                        case TEXT:
                                if(temp.type != STR)
                                    return pass;
                                else
                                    std::cout << "text " << temp.value << ":\n";
                                break;

                        case TEXT_TYPE:
                                if(temp.type != WORD)
                                    return pass;
                                else
                                    std::cout << "text type " << temp.value << ":\n";
                                break;

                        case TEXT_DIR:
                                if(temp.type != WORD)
                                    return pass;
                                else
                                    std::cout << "text dir " << temp.value << ":\n";
                                break;

                        case NAME:
                                if(temp.type != WORD)
                                    return pass;
                                else
                                    std::cout<< "name " << temp.value << ":\n";
                                break;

                        case NONE:
                            break;
            
                        default:
                            break;
                    }
                    //stugeluya hramani parametri type@ u kaxvac dranic tokennera qashelu stugi 
                    temp = tokenizer(input);
                }

                //stugi ete optiona  sksi optionneri parametreri  typer@ stugi u eli tokenner qashi 
                //ete option chi stugi comand i parameteri typa te che
            }
            arg_type opt_type;
            parameter opt_param;
            while(temp.value != "\n")
            {   
                std::cout << "\toption part\n\n";
                if(!Registrator::find_option(comand,temp.value)) 
                    return pass;
                std::cout << "option = " << temp.value << "\n";
                opt_type = Registrator::get_option_type(comand,temp.value);
                if(opt_type == OPTION)
                {
                    std::cout << "option type = OPTION \n";
                    parameter opt_param = Registrator::get_option_parameter(comand,temp.value);
                    std::cout << "temp " << temp.value << " param " << opt_param << "\n";
                    std::cout << "option param type =" << opt_param << "\n";
                    temp = tokenizer(input);
                    if(Registrator::find_comand(temp.value) || Registrator::find_option(comand,temp.value))
                        return pass;
                    switch (opt_param)
                    {
                    case NUM_P:
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << "option value = " << temp.value << "\n";
                        break;


                    case COORD:
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << "option value = " << temp.value  << "\t";
                            temp = tokenizer(input);
                            if(temp.type != NUM)
                                return pass;
                            else 
                                std::cout << temp.value << "\n";
                            
                        break;

                    case COORD2:
                        if(temp.type != NUM)
                            return pass;
                        else 
                            std::cout << "option value = " << temp.value  << "\t";
                            for(int i =0; i < 3; i++)
                            {
                                temp = tokenizer(input);
                                if(temp.type != NUM)
                                    return pass;
                                else 
                                    std::cout << temp.value << "\t";
                            }
                            std::cout << "\n";
                        break;

                    case COLOR:
                        if(temp.type == WORD)
                            std::cout << "option chek_map\n";
                        else
                        { 
                            if(temp.type != NUM)
                                return pass;
                            else 
                                //check vor tver@ 0->255i mej en
                                std::cout << "option value = " << temp.value  << "\t";
                                for(int i =0; i < 3; i++)
                                {
                                    temp = tokenizer(input);
                                    if(temp.type != NUM)
                                        return pass;
                                    else 
                                        std::cout << temp.value << "\t";
                                }
                                std::cout << "\n";
                            }
                        break;

                        case TEXT:
                                if(temp.type != STR)
                                    return pass;
                                else
                                    std::cout << " option text " << temp.value << ":\n";
                                break;

                        case TEXT_TYPE:
                                if(temp.type != WORD)
                                    return pass;
                                else
                                    std::cout << " option text type " << temp.value << ":\n";
                                break;

                        case TEXT_DIR:
                                if(temp.type != WORD)
                                    return pass;
                                else
                                    std::cout << " option text dir " << temp.value << ":\n";
                                break;

                        case NAME:
                                if(temp.type != WORD)
                                    return pass;
                                else
                                    std::cout<< " option name " << temp.value << ":\n";
                                break;

                        case NONE:
                            break;
            
                        default:
                            break;
                    }
                
                }
                else
                {
                    std::cout << "option type = FLAG \n";
                    parameter opt_param = Registrator::get_option_parameter(comand,temp.value);
                    std::cout << "option param type =" << opt_param << "\n";
                }
                temp = tokenizer(input);
            }
        }
        else return pass;
    }






    // while (temp.value != "\n" )
    // {
    //     std::cout << temp.value << " :: " << temp.type << "\n";
    //     temp = tokenizer(input);
    // } 
    
    return 1;
}
