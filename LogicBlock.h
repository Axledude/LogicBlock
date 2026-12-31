
////================================================================================================================////
/**
 * @author  axledude 14-12-2026
 * @breif   This library like class file encapsulates the essence of a logic block diagram with the functionality of a
 *          mcus digital asignment pins as reference for inputs and outputs, purely object oriented and suitble for
 *          users who wanna do quick logical expressions like how a cpu does in its architecture.
*/
////================================================================================================================////
#ifndef PLATFORMIO_PROJECTS_LOGICBLOCK_H
#define PLATFORMIO_PROJECTS_LOGICBLOCK_H
#include <Arduino.h>
// #include <MCUDebugger.h>
#include <vector>
#include <type_traits>

#if defined(BOOLSTRING_SIZE_MAX)
    #define BOOLSTRING_SIZE uint32_t
#elif defined(BOOLSTRING_SIZE_MED)
    #define BOOLSTRING_SIZE uint16_t
#else
    #define BOOLSTRING_SIZE uint8_t
    // add in a macro that determinds input and output size of the vector
#endif

#define BITMASK(n) (1u<<n)
#define BOOLSTRING_BYTE_SIZE sizeof(BOOLSTRING_SIZE)
#define BOOLSTRING_BIT_SIZE sizeof(BOOLSTRING_SIZE)*8

typedef BOOLSTRING_SIZE BoolString;             // all outputs concatenated as a nbit int
typedef uint64_t ExtendedBoolString;
typedef uint8_t Pin;
using std::vector;

using DigitalSignals = BoolString;
using AnalogSignals  = vector<BoolString>;      // use as selectors in constructor

template<typename InTp, typename OutTp>
class LogicBlock {
    using logicPtr = OutTp(*)(InTp);
    logicPtr logic;
    vector<Pin>                                 //  exchangable meanings for "PinNam" or "PinValue"
        inputs,                                 // { D0,D3,D4,D2 } == { (!2)(4)(!3)(!0) |   0100   }
        outputs;                                // {  A0, A1, A2 } == { (8ub)(8ub)(8ub) | 0|127|255}
    InTp inputStates;
    OutTp outputStates;
public:
    uint8_t inpNum, otpNum;
    LogicBlock(const vector<Pin>& inp, const vector<Pin>& otp, PinMode inMode = INPUT_PULLDOWN)
        : logic(nullptr), inputs(inp), outputs(otp), inpNum(inp.size()), otpNum(otp.size()) {
        // Initialise InputPins
        if constexpr        (std::is_same_v<InTp, DigitalSignals>) {
            for (const Pin &pin: inputs) pinMode(pin, inMode);
        } else if constexpr (std::is_same_v<InTp, AnalogSignals>) {
            analogReadResolution(BOOLSTRING_BIT_SIZE);
            inputStates.resize(inputs.size());
            for (const Pin &pin: inputs) pinMode(pin, INPUT_ANALOG);
        }
        // Initialise OutputPins
        if constexpr        (std::is_same_v<OutTp, DigitalSignals>) {
            for (const Pin &pin: outputs) pinMode(pin, OUTPUT);
        } else if constexpr (std::is_same_v<OutTp, AnalogSignals>) {
            for (const Pin &pin: outputs) analogWrite(pin, 0);
        }
        readInputs();
        writeOutputs();
    }
    /**/
    void readInputs();                          // reads the current states and saves
    // void writeDigitalOutputs() const;
    void writeOutputs() const;                  // writes to the DigitalPins and saves
    void run(logicPtr passedFn);                // wraps the passed function that considers the return type to be used
    void run();                                 // remembers previous called logic, and itterates
    void sampleRun(logicPtr passedFn);          // wraps the passed function that considers the return type to be used
    void manualSetInputPins(BoolString set);    // manually sets the current saves of InputStates
    void manualSetOutputPins(BoolString set);   // manually sets the current saves of OutputStates
    // Getter methods
    vector<Pin> getInputPins() {return inputs;}
    vector<Pin> getOutputPins() {return outputs;}
    InTp getInputStates() {return inputStates;}
    OutTp getOutputStates() {return outputStates;}

#ifdef DEBUGGER
    // Serial Printing Functions
    void printInputStates() {
    }
    void printOutputStates() {
    }
#endif
};

// HELPER EXAMPLE METHODS
BoolString concatenateInpStates(vector<Pin>& inputs);
vector<Pin> slice(BoolString& boolstring);

inline BoolString ignoreBitOne(BoolString inp)   { return inp & ~BITMASK(0); }
inline BoolString ignoreBitTwo(BoolString inp)   { return inp & ~BITMASK(1); }
inline BoolString ignoreBitThree(BoolString inp) { return inp & ~BITMASK(2); }
inline BoolString ignoreBitFour(BoolString inp)  { return inp & ~BITMASK(3); }
BoolString simpleLogic(BoolString inp);

#ifdef DEBUGGER
    // Serial Printing Functions
#endif
#endif //PLATFORMIO_PROJECTS_LOGICBLOCK_H