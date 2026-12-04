#pragma once

#ifdef BOOST_DATE_TIME_NO_LIB
#else
    #define BOOST_DATE_TIME_NO_LIB
#endif


#include <boost/interprocess/managed_shared_memory.hpp>
#include <chrono>
#include <thread>
#include<string>
#include <stdexcept>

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

    bool is_open(){
        return (data != nullptr);
    }
};

template<typename T>
Handle<T> open(const std::string& shm_name = SHM_NAME,const std::string& var_name=VAR_NAME){
    ipc::shared_memory_object::remove(shm_name.c_str());
    Handle<T> handle{
        ipc::managed_shared_memory(
            ipc::create_only,
            shm_name.c_str(),sizeof(T) + 4096
        )
    };
    handle.data = handle.seg.template construct<T>(var_name.c_str())();
    return handle;
}
inline
void close(const std::string& shm_name = SHM_NAME){
    ipc::shared_memory_object::remove(shm_name.c_str());
}

template<typename T>
Handle<T> join(int tries = 100,int time_between_atempts_ms=50,const std::string& shm_name=SHM_NAME,const std::string& var_name=VAR_NAME){
    for(int i = 0 ; i < tries ; i++){
        try{
            Handle<T> handle{ 
                ipc::managed_shared_memory(ipc::open_only,shm_name.c_str())
            };
            auto found = handle.seg.template find<T>(var_name.c_str());
            if(found.first){
                handle.data = found.first;
                return handle;
            }
        }catch(const ipc::interprocess_exception&){}
        std::this_thread::sleep_for(std::chrono::milliseconds(time_between_atempts_ms));
    }
    throw std::runtime_error("Shm::join : timed out");
}
template<typename T>
Handle<T> join(const std::string& shm_name=SHM_NAME,const std::string& var_name=VAR_NAME){
    return join<T>(100,50,shm_name,var_name);
}

}