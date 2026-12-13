//#include "main.hpp"
#include "Application.h"

int main(int argc, const char* argv[])
{
    Application app(argc, argv);
    app.init("BA");
    return app.run();
}
