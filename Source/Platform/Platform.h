#pragma once

#ifndef PLATFORM_WINDOWS
    #if defined(_WIN32) || defined(_WIN64)
        #define PLATFORM_WINDOWS 1
    #endif
#endif

#ifndef PLATFORM_WINDOWS
static_assert(false, "No platform specification available!");
#endif