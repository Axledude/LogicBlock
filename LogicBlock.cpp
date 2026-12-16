#include "LogicBlock.h"

    // EXTERNAL ENCODER
BoolString concatenate(vector<DigitalPin>& inputs) {
    BoolString boolstring =0;
    for (size_t i=0; i<inputs.size(); ++i) { // lookup each store
        if (digitalRead(inputs[i]) == HIGH)  // check if HIGH
            boolstring |= BITMASK(i);        // asign as read
    }
    return boolstring;
}
    // EXTERNAL DECODER
vector<DigitalPin> slice(BoolString& boolstring) {
    vector<DigitalPin> stateOutputs;
    for (size_t i=0; i < MAX_BOOLSTRING_BIT_SIZE; ++i) { // lookup each store
        boolstring &= BITMASK(i);
        DigitalPin single = boolstring >> i;
        stateOutputs.emplace_back(single);       // {bit1, bit2, ...<-bit3 etc
    }
    return stateOutputs; // not to be confused with pinNumber
}
    // 1. ENCODER: Read physical input pins into a single bitmask
BoolString LogicBlock::readInputs() const {
    BoolString state = 0;
    for (size_t i = 0; i < inputs.size(); ++i) {
        if (digitalRead(inputs[i]) == HIGH)
            state |= BITMASK(i);
    }
    return state;
}
    // 2. DECODER: Write a bitmask directly to physical output pins
void LogicBlock::writeOutputs(BoolString outState) const {
    for (size_t i = 0; i < outputs.size(); ++i) {
        uint8_t level = outState & BITMASK(i) ? HIGH : LOW;
        digitalWrite(outputs[i], level);
    }
}

void LogicBlock::run(logicPtr passedFn) {
    if (passedFn == nullptr) return; // Guard against calling an unassigned pointer
    this->logic = passedFn;
        // INPUT
    BoolString inBits = readInputs();
        // PROCESS
    BoolString outBits = passedFn(inBits);
        // OUTPUT
    writeOutputs(outBits);
}

// BULK BITWISE OPERATIONS FOR LOGIC.
// example quick helper logics
BoolString ignoreBitOne(BoolString inp)   { return inp & ~BITMASK(0); }
BoolString ignoreBitTwo(BoolString inp)   { return inp & ~BITMASK(1); }
BoolString ignoreBitThree(BoolString inp) { return inp & ~BITMASK(2); }
BoolString ignoreBitFour(BoolString inp)  { return inp & ~BITMASK(3); }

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

// Logic Block Repo changes here