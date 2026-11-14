#pragma once
#include<iostream>
#include<vector>



namespace util{

template<typename T>
struct vec : std::vector<T> {
    
    size_t find(T& target){
        for(size_t i = 0 ; i < this->size() ; i++){
            if(this->at(i) == target){
                return i;
            }
        }
        return this->end();
    }
};




} // namespace util