#pragma once

#include "Helper.h"

std::string floatToString(float v) {
    std::ostringstream streamObj;
    streamObj << std::fixed;
    streamObj << std::setprecision(2);
    streamObj << v;

    return streamObj.str();
}