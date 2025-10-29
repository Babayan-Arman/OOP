#include "parser.h"
#include "comands.h"

int main ()
{

    std::cout << "start\n\n";
std::cout << "\t\tprint test\n\n";
   // Registrator::get_comands();
    add_slide::register_cmd();
    add_text::register_cmd(); 
    Registrator::print_Comands();


   std::cout << parser(std::cin) << " answer";

    return 0;
}