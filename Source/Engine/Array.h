#pragma once
#include <vector>

// TODO: no time to waste, just use std::vector and write utils for now
class Array
{
    
};

class ArrayUtils
{
public:
    template <typename Type>
    static void RemoveAndSwap(std::vector<Type>& array, size_t removeAtIndex);
};

template <typename Type>
void ArrayUtils::RemoveAndSwap(std::vector<Type>& array, size_t removeAtIndex)
{
    if (removeAtIndex < array.size() - 1) 
    {
        array[removeAtIndex] = std::move(array.back());
    }
    array.pop_back();
}
