#pragma once
#include "RHIOutput.h"

class RHI
{
public:
    RHI();
    ~RHI();
    
    virtual RHIOutput* CreateRHIOutput() = 0;
    
    static RHI* GetInstance();
};
