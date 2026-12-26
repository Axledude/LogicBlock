#include "LogicBlock.h"

//====================================================================================================================//
    // 1. ENCODERS: Read DIGITAL/ANALOG input pins into their respective containers
template<typename InTp, typename OutTp>
void LogicBlock<InTp,OutTp>::readInputs() {
    if constexpr (std::is_same_v<InTp, DigitalSignals>) {
        BoolString state = 0;
        for (size_t i = 0; i < inputs.size(); ++i) {
            if (digitalRead(inputs[i]) == HIGH) state |= BITMASK(i);
        }
        inputStates = state;
    } else if constexpr (std::is_same_v<InTp, AnalogSignals>) {
        for (size_t i = 0; i < inputs.size(); ++i) {
            inputStates[i] = analogRead(inputs[i]);
        }
    }
}
    // 2. DECODER: Write a bitmask directly to physical output pins
//====================================================================================================================//

// 3. RUNS: methods for executing / saving / passing the objects data and function on call.
template<typename InTp, typename OutTp>
void LogicBlock<InTp,OutTp>::writeOutputs() const {
    if constexpr (std::is_same_v<OutTp, DigitalSignals>) {
        for (size_t i = 0; i < outputs.size(); ++i) {
            uint8_t level = outputStates & BITMASK(i) ? HIGH : LOW;
            digitalWrite(outputs[i], level);
        }
    } else if constexpr (std::is_same_v<OutTp, AnalogSignals>) {
        for (size_t i = 0; i < outputs.size() && i < outputStates.size(); ++i) {
            analogWrite(outputs[i], outputStates[i]);
        }
    }
}

template<typename I, typename O>
void LogicBlock<I,O>::run(logicPtr passedFn) {
    if (passedFn == nullptr) return;    // Guard against calling an unassigned pointer
    this->logic = passedFn;             // Stores logic for next run
    outputStates = logic(inputStates);
}
template<typename I, typename O>
void LogicBlock<I,O>::run() {
    if (logic == nullptr) return;
    outputStates = logic(inputStates);
}
    // Takes current states of pins as called
template<typename I, typename O>
void LogicBlock<I,O>::sampleRun(logicPtr passedFn) {
    if (passedFn == nullptr) []{Serial.println("LogicBlock: passedFn is nullptr"); return;}; // Guard against calling an unassigned pointer
    readInputs();                           // READ
    outputStates = passedFn(inputStates);   // PROCESS
    writeOutputs();                         // WRITE
}
//====================================================================================================================//
    // 4. DEBUG & HELPER METHODS: all object alterations and processes
BoolString concatenateInpStates(vector<Pin>& inputs) {
    BoolString boolstring =0;
    for (size_t i=0; i<inputs.size(); ++i) { // lookup each store
        if (digitalRead(inputs[i]) == HIGH)  // check if HIGH
            boolstring |= BITMASK(i);        // asign as read
    }
    return boolstring;
}

// TODO needs a different element type -> DigitalPin is used to actually reference the pin name
vector<Pin> slice(BoolString& boolstring) {
    vector<Pin> stateOutputs;
    for (size_t i=0; i < BOOLSTRING_BIT_SIZE; ++i * BOOLSTRING_BYTE_SIZE ) {  // lookup each store
        boolstring &= BITMASK(i);
        Pin single = boolstring >> i;
        stateOutputs.emplace_back(single);       // {bit1, bit2, ...<-bit3 etc
    }
    return stateOutputs; // not to be confused with pinNumber
}

// TODO implement actual asigning logic based on DIGITAL/ANALOG
template<typename I, typename O>
void LogicBlock<I,O>::manualSetInputPins(BoolString set) {inputs = slice(set);}
template<typename I, typename O>
void LogicBlock<I,O>::manualSetOutputPins(BoolString set) {outputs = slice(set);}

BoolString simpleLogic(BoolString inp) {
    // extractig elements
    bool a = inp & BITMASK(0);
    bool b = inp & BITMASK(1);

    // reconstructing expressions
    BoolString out = 0;
    if (a && b) out |= BITMASK(0); // Output 0 = A AND B
    if (!a)     out |= BITMASK(1); // Output 1 = NOT A
    return out;
}


template class LogicBlock<DigitalSignals, DigitalSignals>;
template class LogicBlock<AnalogSignals, DigitalSignals>;
template class LogicBlock<DigitalSignals, AnalogSignals>;
template class LogicBlock<AnalogSignals, AnalogSignals>;
