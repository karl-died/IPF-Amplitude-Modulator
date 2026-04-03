/*
  ==============================================================================

    Diracify.h
    Created: 18 Feb 2026 6:31:40pm
    Author:  Karl Diedrichsen

  ==============================================================================
*/

#pragma once
#include <cmath>

class Diracify
{
public:
    Diracify() {}
    ~Diracify() {}
    
    enum Mode {
        TWO_WAY,
        ONE_WAY,
        RECTIFY
    };
    
    void setMode(Mode mode)
    {
        this->mode = mode;
    }
    
    float process(float x)
    {
        if(std::signbit(prevSample) != std::signbit(x) && counter > 0)
        {
            prevSample = x;
            float res = 256 * gain * accumulator / counter;
            accumulator = 0.0f;
            counter = 0;
            mode = modeParam;
            return res;
        }
        else
        {
            prevSample = x;
            switch(mode)
            {
                case TWO_WAY:
                    accumulator += x;
                    break;
                case ONE_WAY:
                    if(x > 0.0f)
                        accumulator += x;
                    break;
                case RECTIFY:
                    accumulator += abs(x);
                    break;
            }
            counter++;
            return 0.f;
        }
    }
    
    void process(float* buffer, int size)
    {
        float d = 1.0f / size;
        for(int i = 0; i < size; i++)
            buffer[i] = process(buffer[i]);
    }
    
private:
    
    float prevSample = 0.0f;
    float accumulator = 0.0f;
    int counter = 0;
    
    Mode modeParam = TWO_WAY;
    Mode mode = TWO_WAY;
    
    float integrator = 0.0f;
    float leak = 0.02;
    
    float gain = 0.01f;
};
