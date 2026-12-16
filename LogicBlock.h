/*
 * @author      axledude
 * @dateissued  14-12-2026
 * @breif       This library like class file encapsulates the essence of a logic block diagram with the functionality
 *              of a mcus digital asignment pins as reference for inputs and outputs, purely object oriented and
 *              suitble for users who wanna do quick logical expressions like how a cpu does in its architecture.
*/
#ifndef PLATFORMIO_PROJECTS_LOGICBLOCK_H
#define PLATFORMIO_PROJECTS_LOGICBLOCK_H
#include <Arduino.h>
#include <vector>

#if defined(BOOLSTRING_SIZE_MAX)
    #define BOOLSTRING_SIZE uint32_t
#elif defined(BOOLSTRING_SIZE_MED)
    #define BOOLSTRING_SIZE uint16_t
#else
    #define BOOLSTRING_SIZE uint8_t
    // add in a macro that determinds input and output size of the vector
#endif

#define BITMASK(n) (1<<n)
#define MAX_BOOLSTRING_BIT_SIZE sizeof(BOOLSTRING_SIZE)*8

typedef uint8_t DigitalPin; // general pin number
typedef BOOLSTRING_SIZE BoolString; // all outputs concatenated as a 8bit int

using std::vector;

class LogicBlock {
    using logicPtr = BoolString(*)(BoolString); // function pointer attaches
    logicPtr logic;
    vector<DigitalPin>
        inputs,  // { D0,D3,D4,D2 } == { (!2)(4)(!3)(!0) | 0100 }
        outputs; // { D7,D8,D1,D5 } == {  (5)(!1)(8)(7)  | 1011 }
public:
    uint8_t inpNum, otpNum;
    LogicBlock(const vector<DigitalPin>& inp,const vector<DigitalPin>& otp) : inputs(inp), outputs(otp) {
        this->inpNum = inp.size();
        this->otpNum = otp.size();
        for (DigitalPin& pin : inputs)  { pinMode(pin, INPUT ); }
        for (DigitalPin& pin : outputs) { pinMode(pin, OUTPUT); }
    }
    // devNote - this is similar to {this->inputs = inp} for private fields
    // its signatured as bool but DigitalPins can be casted as (bool) onto the inp/otp
    BoolString readInputs() const;                //
    void writeOutputs(BoolString outState) const; //
    void run(logicPtr passedFn);            // wraps the passed function that considers the return type to be used
#ifdef DEBUGGER
    // Serial Printing Functions
#endif
};

// HELPER EXAMPLE METHODS
BoolString concatenate(vector<DigitalPin>& inputs);
vector<DigitalPin> slice(BoolString& boolstring);

BoolString ignoreBitOne(BoolString cntInput);
BoolString ignoreBitTwo(BoolString cntInput);
BoolString ignoreBitThree(BoolString cntInput);
BoolString ignoreBitFour(BoolString cntInput);
BoolString simpleLogic(BoolString inp);

#ifdef DEBUGGER
    // Serial Printing Functions
#endif
#endif //PLATFORMIO_PROJECTS_LOGICBLOCK_H