#pragma once
#include <cassert>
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
    
    template <typename Type>
    static void RemoveAndSwap(std::vector<Type>& array, typename std::vector<Type>::iterator it);
};

template <typename Type>
void ArrayUtils::RemoveAndSwap(std::vector<Type>& array, size_t removeAtIndex)
{
    assert(removeAtIndex < array.size() && "Index out of bounds!");
    if (removeAtIndex < array.size() - 1) 
    {
        array[removeAtIndex] = std::move(array.back());
    }
    array.pop_back();
}

template <typename Type>
void ArrayUtils::RemoveAndSwap(std::vector<Type>& array, typename std::vector<Type>::iterator it)
{
    assert(array.begin() <= it && it < array.end() && "Index out of bounds!");
    if (it != array.end() - 1) 
    {
        *it = std::move(array.back());
    }
    array.pop_back();
}