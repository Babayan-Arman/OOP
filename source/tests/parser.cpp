// #include "parser.h"
// #include "comands.h"

// int main ()
// {

//     std::cout << "start\n\n";
// std::cout << "\t\tprint test\n\n";
//    // Registrator::get_comands();
//    add_slide::register_cmd();
//    Registrator::print_Comands();
//    add_text::register_cmd(); 

//     cmd_config cnfg;

//     cnfg = parser(std::cin);

//     std::cout << "\n\n******************\n\n";
//     if(cnfg.is_valid())
//     {
    
//         std::vector<std::string> temp1,temp2;
//         std::cout << "comand :: " << cnfg.get_cmd() << "\n";
//         std::cout << "value :: " << cnfg.get_cmd_val() << "\n";
//         temp1 = cnfg.get_opts();
//         temp2 = cnfg.get_opt_vals();
//         for(int i =0 ; i < temp1.size(); i ++)
//         {
//             std::cout << "option :: " << temp1[i] << "\n";
//             std::cout << "value :: " << temp2[i] << "\n";
//         }
            
//     }
//     else
//         std::cout << "somethig wrong";
//    //std::cout << parser(std::cin) << " answer";

//     return 0;
// }