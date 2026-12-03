#include <cpr/cpr.h>
#include <iostream>

// cpr library found at https://github.com/libcpr/cpr
// Module 6B lab use cpr to fetch a different webpage. How many lines of output were in the response?

int main()
{
    cpr::Response r = cpr::Get(cpr::Url{"https://netbsd.org"});
    std::cout << r.status_code << std::endl;
    std::cout << r.header["content-type"] << std::endl;
    std::cout << r.text << std::endl;

    return 0;
}