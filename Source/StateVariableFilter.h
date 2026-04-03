//
//  StateVariableFilter.hpp
//  AmpFilterTest
//
//  Created by Karl Diedrichsen on 26.08.24.
//

#ifndef StateVariableFilter_hpp
#define StateVariableFilter_hpp

#include <stdio.h>
#include <cmath>
//#define M_PI 3.14159265

class StateVariableFilter
{
public:
    enum Type
    {
        HIGHPASS,
        BANDPASS,
        LOWPASS,
        NOTCH
    };
    StateVariableFilter();
    StateVariableFilter(double frequency, double q, StateVariableFilter::Type type);
    StateVariableFilter(double sampleRate, double frequency, double q, StateVariableFilter::Type type);
    float process(float);
    void process(float*, int);
    
    void setSampleRate(double);
    void setFrequency(double);
    void setQ(double);
    void setType(StateVariableFilter::Type);
    
private:
    StateVariableFilter::Type outputType;
    double fs = 48000.0;
    double f0 = 0.0;
    double f1 = 0.0;
    double q0 = 0.5;
    double q1 = 2.0;
    double d1 = 0.0;
    double d2 = 0.0;
};

#endif /* StateVariableFilter_hpp */
