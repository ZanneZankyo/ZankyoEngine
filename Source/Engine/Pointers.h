#pragma once

#include <iostream>
#include <utility> // std::exchange

template <typename T>
class UniquePtr 
{
public:
    explicit UniquePtr(T* ptr = nullptr) noexcept : Ptr(ptr) {}
    ~UniquePtr() noexcept { delete Ptr; }
    
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;
    
    UniquePtr(UniquePtr&& other) noexcept 
        : Ptr(std::exchange(other.Ptr, nullptr)) 
    {}
    
    T* Release() noexcept 
    {
        return std::exchange(Ptr, nullptr);
    }

    void Reset(T* ptr = nullptr) noexcept 
    {
        delete Ptr;
        Ptr = ptr;
    }
    
    UniquePtr& operator=(UniquePtr&& other) noexcept 
    {
        if (this != &other)
        {
            delete Ptr;
            Ptr = std::exchange(other.Ptr, nullptr);
        }
        return *this;
    }
    
    UniquePtr& operator=(T* ptr) noexcept {
        Reset(ptr);
        return *this;
    }
    
    UniquePtr& operator=(std::nullptr_t) noexcept {
        Reset();
        return *this;
    }
    
    bool operator!=(std::nullptr_t) noexcept {
        return Ptr != nullptr;
    }
    
    T& operator*() const noexcept { return *Ptr; }
    T* operator->() const noexcept { return Ptr; }
    T* Get() const noexcept { return Ptr; }
    bool IsValid() const noexcept { return Ptr != nullptr; }
    
    
private:
    T* Ptr = nullptr;
};
