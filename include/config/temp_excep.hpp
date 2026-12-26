#pragma once

#include "types.hpp"

class TempException{
    private:
        string message;

    public:
        TempException(stringview msg): message{msg} {}

        stringview what() const {return message;}

};