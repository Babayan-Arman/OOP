#include "parser.h"
#include "comands.h"
#include "producer.h"

int main ()
{

    std::cout << "start\n\n";
    std::cout << "\t\tprint test\n\n";
    add_slide::register_cmd();
    add_text::register_cmd(); 
    Registrator::print_Comands();

    cmd_config cnfg;
    producer prdcer;
    std::vector<std::string> temp1,temp2;


    for(int i = 0; i < 3; i++)
    {
        cnfg = parser(std::cin);

        
        std::cout << "\n\n******************\n\n";
        if(cnfg.is_valid())
        {
        
            
            std::cout << "comand :: " << cnfg.get_cmd() << "\n";
            std::cout << "value :: " << cnfg.get_cmd_val() << "\n";
            temp1 = cnfg.get_opts();
            temp2 = cnfg.get_opt_vals();
            for(int i =0 ; i < temp1.size(); i ++)
            {
                std::cout << "option :: " << temp1[i] << "\n";
                std::cout << "value :: " << temp2[i] << "\n";
            }
            std::cout << "\n\n";
            prdcer.set_cmd(cnfg.get_cmd(),cnfg.get_cmd_val());
            for(int i =0 ; i < temp1.size(); i ++)
            {
            prdcer.set_opt(temp1[i],temp2[i]);
            }
    
        }
        else
            std::cout << "somethig wrong";


        if(cnfg.get_cmd() == "add_slide")
        {
            slide *s = dynamic_cast<slide*>(prdcer.get_product());
            s->print_slide();
        }
        else if(cnfg.get_cmd() == "add_text")
        {
            text_obj *t = dynamic_cast<text_obj*>(prdcer.get_product());
            t->print_text();
        }
        
    }

    return 0;
}