/*
  ==============================================================================

    IPF.h
    Created: 1 Apr 2026 9:21:37pm
    Author:  Karl Diedrichsen

  ==============================================================================
*/

#pragma once
#include <cmath>

template<int N>
class IPF
{
public:
    IPF() {}
    ~IPF() {}
    
    void setCoefficients(std::array<float, N + 1> coeffs)
    {
        alpha = coeffs[0];
        
        for(int i = 0; i < N; i++)
            beta[i] = coeffs[i + 1];
        
        gs = 0;
        
        for(int i = 0; i < N + 1; i++)
            gs += coeffs[i];
    }
    
    float getNext(float x, float mix)
    {
        float sum = 0;
        
        for(int i = 0; i < N; i++)
            sum += beta[i] * std::exp(state[0] - state[i + 1]);
        
        float arg = (state[0] - sum) / alpha;
        
        for(int i = N; i > 0; i--)
            state[i] = state[i - 1];
        
        float res;
        
        if(arg > 0)
            res = (mix) * abs(tanh(x)) + (1.f - mix) * state[0] - log(arg);
        else
            res = (mix) * abs(tanh(x)) + (1.f - mix) * gs;
        
        state[0] = res;
        return res;
    }
    
private:
    float alpha = 0.f;
    std::array<float, N> beta{0.f};
    std::array<float, N + 1> state{0.f};
    float gs = 0.f;
};
