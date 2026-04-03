//
//  StateVariableFilter.cpp
//  AmpFilterTest
//
//  Created by Karl Diedrichsen on 26.08.24.
//

#include "StateVariableFilter.h"


StateVariableFilter::StateVariableFilter() : StateVariableFilter(44100, 1000, 0.5, LOWPASS)
{
}

StateVariableFilter::StateVariableFilter(double frequency,
                                         double q,
                                         StateVariableFilter::Type type)
    : StateVariableFilter(44100, frequency, q, type)
{
}

StateVariableFilter::StateVariableFilter(double sampleRate,
                                         double frequency,
                                         double q,
                                         StateVariableFilter::Type type)
{
    outputType = type;
    fs = sampleRate;
    f0 = frequency;
    f1 = 2.0 * sin(M_PI * f0 / fs);
    
    if(q < 0.5)
        q0 = 0.5;
    else
        q0 = q;
    
    q1 = 1.0 / q0;
    d1 = 0.0;
    d2 = 0.0;
}

void StateVariableFilter::setType(StateVariableFilter::Type type)
{
    outputType = type;
}

void StateVariableFilter::setFrequency(double frequency)
{
    f0 = frequency;
    f1 = 2.0 * sin(M_PI * f0 / fs);
}

void StateVariableFilter::setSampleRate(double sampleRate)
{
    fs = sampleRate;
    f1 = 2.0 * sin(M_PI * f0 / fs);
}

void StateVariableFilter::setQ(double q)
{
    if(q < 0.5)
        q0 = 0.5;
    else
        q0 = q;
    
    q1 = 1.0 / q0;
}

float StateVariableFilter::process(float sample)
{
    double L = d2 + (f1 * d1);
    double H = sample - L - (q1 * d1);
    double B = (f1 * H) + d1;
    
    d1 = B;
    d2 = L;
    
    switch(outputType)
    {
        case HIGHPASS:
            return H;
        case BANDPASS:
            return B;
        case LOWPASS:
            return L;
        case NOTCH:
            return H + L;
    }
}

void StateVariableFilter::process(float* buffer, int numSamples)
{
    for(int i = 0; i < numSamples; i++)
        buffer[i] = process(buffer[i]);
}
