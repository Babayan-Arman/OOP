#pragma once

#include "presentation.h"
#include <memory>

class action
{
public:
    virtual ~action() {}
    virtual void execute(presentation& pres) = 0;
    virtual void undo(presentation& pres) = 0;
};
