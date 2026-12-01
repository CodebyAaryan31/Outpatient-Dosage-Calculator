#ifndef DOSE_EXCEPTION_H
#define DOSE_EXCEPTION_H

#include <stdexcept>
#include <string>

using namespace std;

class DoseException : public runtime_error
{
public:

    DoseException(string message)
        : runtime_error(message)
    {
    }
};

#endif