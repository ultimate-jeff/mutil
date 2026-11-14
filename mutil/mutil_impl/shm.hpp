#pragma once

#ifdef BOOST_DATE_TIME_NO_LIB
#else
    #define BOOST_DATE_TIME_NO_LIB
#endif


#include <boost/interprocess/managed_shared_memory.hpp>
#include <chrono>
#include <thread>

namespace Shm{

#ifdef SHM_NAME
#else
    #define SHM_NAME "interprocess_shared_memory"
#endif

#ifdef VAR_NAME
#else
    #define VAR_NAME "shm"
#endif


namespace ipc = boost::interprocess;

template<typename T>
struct Handle{
    ipc::managed_shared_memory seg;
    T* data = nullptr;
};

template<typename T>
Handle<T> open(){
    ipc::shared_memory_object::remove(SHM_NAME);
    Handle<T> handle{
        ipc::managed_shared_memory(
            ipc::create_only,
            SHM_NAME,sizeof(T) + 4096
        )
    };
    handle.data = handle.seg.template construct<T>(VAR_NAME)();
    return handle;
}
void close(){
    ipc::shared_memory_object::remove(SHM_NAME);
}

template<typename T>
Handle<T> join(int tries = 100,int time_between_atempts_ms=50){
    for(int i = 0 ; i < tries ; i++){
        try{
            Handle<T> handle{ 
                ipc::managed_shared_memory(ipc::open_only,SHM_NAME)
            };
            auto found = handle.seg.template find<T>(VAR_NAME);
            if(found.first){
                handle.data = found.first;
                return handle;
            }
        }catch(const ipc::interprocess_exception&){}
        std::this_thread::sleep_for(std::chrono::milliseconds(time_between_atempts_ms));
    }
    throw std::runtime_error("Shm::join : timed out");
}

}