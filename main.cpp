#include "app.hpp"


#include <iostream>
#include <cstdlib>
#include <stdexcept>

int main()
{
    vw::app application;
    try
    {
        application.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
