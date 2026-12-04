----- mutil -----
made by Matthew R

#description :
mutil is a c++ utilaties library 

# how to use :
first place the mutil folder in to the include 




#feachures:

 - mutil includes sone of the standard library and puts some of the stuff in the global namespace 
 - mutil also has a boost::interprocess wrapper in the Shm namespace
 - mutil has a linked list type called List
 - mutil has a util namespace with random utilaty functions and structs
 
 
# Shm:
the Shm is meant to make it simpler to use boost::interprocess

## how to open some interprocsess memory

```c++
#include<mutil/mutil.hpp>

Shm::close(shm_name="my_shm); 
// make shure to first close it when u open and when you are done with the shared memory 

Shm::Handle<my_struct> handle open<my_struct>(shm_name="me_shm,var_name="my_var")
// this opens the shared memory 

if(handle.data == nullptr){ 
    // this means the shared memory failed to open
    ...
}
std::cout << handle.is_open() << std::endl; // this also tells u if its open or not
```
## how to join the shared memory :

```c++
#inclide<mutil/mutil.hpp>


Shm::Handle<my_struct> handle Shm::join<mt_struct>(tries=100, time_between_atempts_ms=50,shm_name="my_shm,var_name="my_var");

if(handle.data == nullptr){
    // failed to join
}

// after this u can use the memory as you like

// u dont need to call a leave function 

```







