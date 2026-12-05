#pragma once
#include "../RHI.h"

class VulkanRHI : public RHI
{
public:
    RHIOutput* CreateRHIOutput() final;
};