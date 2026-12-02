#pragma once

#include "Emitter.h"
#include "../Builtin.h"

#include <set>

namespace shalimar {

// The TMS320C6747 (C6000) as the Shalimar compiler's fourth target: C6000 assembly text, serial,
// every delay slot a NOP - the conventions c90 and cpp11 emit for it, which is what lets one
// emulator run all three and the runtime sit beside a Shalimar program. The register conventions are in VM6747/TMS6747.md, "The shalimar backend's header".
class Tms6747Emitter : public Emitter {
public:
    // A borrowed library name as the C6747's runtime spells it (the catalogue's tms6747 link name: TI's
    // __c6xabi_trunc for trunc); the emulator answers to both.
    std::string symbol(const std::string &name) const override {
        const char *c6x = c6747Symbol(name);
        return c6x ? c6x : name;
    }

    void beginModule(const std::string &sourceName) override;
    void endModule() override;

    void beginFunction(const std::string &name) override;
    void endFunction(int slots) override;

    void loadIntConstant(int32_t value) override;
    void loadRealConstant(double value) override;

    void storeSlot(Slot kind, int slot) override;
    void loadSlot(Slot kind, int slot) override;
    void setArg(Slot kind, int index) override;
    void loadSlotIntoArg(Slot kind, int slot, int index) override;

    bool positionalArguments() const override { return true; }
    int intArgCapacity() const override { return 10; }
    int realArgCapacity() const override { return 10; }
    void setOverflowBlock(int slot, const std::vector<Slot> &kinds) override;
    void spillOverflowArgument(Slot kind, int index, int slot) override;
    void spillArgument(Slot kind, int registerIndex, int slot) override;
    void call(const std::string &name) override;
    void widenAccumulator() override;

    void loadSlotAddress(int slot) override;
    void storeThroughPointer(Slot kind, int pointerSlot) override;
    void loadThroughPointer(Slot kind, int pointerSlot) override;

    void defineGlobals(int slots) override;
    void loadGlobal(Slot kind, int index) override;
    void storeGlobal(Slot kind, int index) override;

    void defineBytes(int id, const std::string &bytes) override;
    void loadBytesAddress(int id) override;

    void label(int id) override;
    void jump(int id) override;
    void jumpIfZero(int id) override;

    // -g: the statement's source position as cl6x spells it, `.dwpsn file "f",line N,column 0,is_stmt,isa 0`,
    // which cpp11 -g writes too (its CLAUDE.md, Version 1.8): vm6747 --debug stops on it, asm6x 1.3 turns it
    // into a .debug_line and lnk6x 1.2 carries that into the image for sim6747 --run --debug. No
    // types and no locations: that is what the C6747 path supports today, and nothing is fabricated.
    void sourceLine(int unit, int line) override;
    void describeFunction(const DebugFunction &function) override;

private:
    size_t prologueMark_ = 0;
    // -g: the function's variables, written as .dwtag once endFunction knows where its slots are
    DebugFunction described_;
    bool hasDescription_ = false;
    int returns_ = 0;
    int globalSlots_ = 0;
    // The TI assembler wants an undefined name declared: what was called, less what this file defines, is `.ref`ed when the module ends.
    std::set<std::string> called_, defined_;
    // A10, B10, A12 and B12 carry arguments seven to ten and are the
    // callee's to keep: a function that loads them saves them in its frame.
    bool usesSavedArgRegs_ = false;
    bool usesSavedPairRegs_ = false;   // A11/B11/A13/B13, which a real in A10-B12 writes
    std::string currentFunction_;
    std::string slotBase_;       // the symbol for this function's slot 0, below A15
    int outgoingBytes_ = 0;      // the widest set of arguments this function passes on the stack
    int incomingBytes_ = 0;      // the arguments it has taken from its own caller's, so far
    void indexEntry(bool argRegs, bool pairRegs);

    // A constant into a register, MVKL then MVKH - the only way to a 32-bit value.
    void constant(const std::string &reg, int32_t value);
    // The address of a slot into `reg`: A15 - base + 8*slot.
    void slotAddress(int slot, const std::string &reg);
    // A load or store of `kind` at *reg, into or from the accumulator or a given register.
    void loadAt(Slot kind, const std::string &addrReg, const std::string &reg);
    void storeAt(Slot kind, const std::string &addrReg, const std::string &reg);
    // The register a positional argument rides in: A4, B4, A6, ...
    static std::string argRegister(int index);
    static std::string pairOf(const std::string &reg);

    // `Lshm<n>` - and under -g `L$shm<n>`, which is what vm6747 --debug reads as a compiler's own label
    // (a name beginning `$`, `.`, `L$` or `L.`) rather than as a function of the program, as c90 and cpp11
    // spell theirs. Without -g nothing moves: the suite's golden holds `Lshm`.
    std::string labelName(int id) const;
    std::string bytesLabel(int id) const;
    std::string returnLabel(int id) const;
};

}
