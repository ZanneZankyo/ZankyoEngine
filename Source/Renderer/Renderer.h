#pragma once

class Renderer
{
public:
    Renderer();
    ~Renderer();
    void Render();
    
    static Renderer* GetInstance();
private:
    int SwapChainIndex = 0;
};