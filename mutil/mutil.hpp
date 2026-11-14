#pragma once

/*
made by Matthew R and William L

this is a utilaty library which contains the folowing 
    - a interprosses shared memory wrapper
    - a standard set of includes
    - a python style list type

*/


#ifdef USE_MINCLUDES //  use mincludes includes a set of standard libs and puts some of them in global namespace
#else
    #define USE_MINCLUDES true
#endif

#include "mutil_impl/includes.hpp"

#include "mutil_impl/shm.hpp"

#include "mutil_impl/list.hpp"

#include "mutil_impl/extras.hpp"

#include "mutil_impl/utils.hpp"

