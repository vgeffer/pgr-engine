#pragma once 


#if defined(_NDEBUG)
    #define PGR_DEBUG_ONLY(...) 
#else
    #define PGR_DEBUG_ONLY(...) __VA_ARGS__
#endif