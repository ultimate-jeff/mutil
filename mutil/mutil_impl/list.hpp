
/*

list.hpp adds lists like in python to c++

a list can only have 1 type per list

example on how to use
```cpp

#include<iostream>
using std::cout;
using std::endl;

#include<list.hpp>


int main(){

    list<int> data;
    
    data.append(3);
    data.append(4);

    data.pop(1);

    cout << data[1];


    if(data.index_exsists(3)){
        cout << data[3] << endl;
    }

    cout << "list has " << data.lenth() << " elms" << endl;
    return 0;
}

```

made by Matthew R and william L
*/

#pragma once


template<typename T>
struct list_item{
    T data;
    list_item<T>* ptr = nullptr;
    //list_item<T>* prev_ptr = nullptr;
};


template<typename T> 
struct list{
    list_item<T>* entry_ptr = nullptr;
    list_item<T>* end_ptr = nullptr;
    size_t elm_count = 0;

    list(){
        list_item<T>* current = entry_ptr;
        while(current != nullptr){
            list_item<T>* next = current->ptr;
            delete current;
            current = next;
        }
    }
    list(const list&) = delete;
    list& operator=(const list&) = delete;

    inline
    list_item<T>* get_raw_index(size_t index){
        if(entry_ptr == nullptr){
            throw std::out_of_range("index " + std::to_string(index) + " out of range (empty list)");
        }
        list_item<T>* last_item_ptr = entry_ptr;
        for(size_t i = 0 ; i < index ; i++){
            if(last_item_ptr->ptr == nullptr){
                throw std::out_of_range("index " + std::to_string(index) + " out of range");
            }
            last_item_ptr = last_item_ptr->ptr;
        }
        return last_item_ptr;
    }
    T& operator[](size_t index){
        list_item<T>* last_item_ptr = get_raw_index(index);
        return last_item_ptr->data;
    }
    const T& operator[](size_t index) const {
        list_item<T>* last_item_ptr = get_raw_index(index);
        return last_item_ptr->data;
    }
    bool index_exsists(size_t index){
        return (index < elm_count);
    }

    void append(T object){
        list_item<T>* item = new list_item<T>;
        item->data = object;
        if(elm_count == 0){
            entry_ptr = item;
        }
        else{
            end_ptr->ptr = item;
        }
        end_ptr = item;
        elm_count++;
    }
    void pop(size_t index){
        list_item<T>* target_item = get_raw_index(index);
        if(target_item == end_ptr){
            end_ptr = (index == 0) ? nullptr : get_raw_index(index - 1);
        }
        if(index == 0){
            entry_ptr = target_item->ptr;
            delete target_item;
            elm_count--;
            return;
        }
        list_item<T>* prev_item = get_raw_index(index - 1);
        prev_item->ptr = target_item->ptr;
        delete target_item;
        elm_count--;
    }
    size_t lenth(){
        return elm_count;
    }
};



