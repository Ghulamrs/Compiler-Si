
#pragma once

#include <string>
#include <vector>

namespace shalimar {

class Driver {
public:
    int run(const std::vector<std::string> &arguments);

    static const char *bannerLine();
    // After run() returned 0: whether to say so - a compile was begun and -nologo was not given.
    bool saysDone() const { return saysDone_; }
    // What this run made, for the line above the one that says it finished: the program, the objects or the assembly.
    std::vector<std::string> produced() const { return produced_; }

private:
    std::string input_;

    std::vector<std::string> companions_;
    bool search_ = true;
    std::string output_;
    std::string targetName_;
    std::string runtimeObject_;
    // Libraries named with --with=, in the order given, holding what `uses <...> = f(...)` declared. See docs/FOREIGN.md.
    std::vector<std::string> libraries_;

    // Set when --version or --help was answered, so run() can leave with 0
    // rather than reporting a usage error the caller did not make.
    bool answered_ = false;
    bool quiet_ = false;   // -nologo: leave out the start-of-compile banner
    bool saysDone_ = false;  // a compile was begun, and the line saying it finished is wanted
    std::vector<std::string> produced_;  // what a run that succeeded made
    std::string program_;
    bool assemblyOnly_ = false;
    bool objectOnly_ = false;

    bool debug_ = false;
    // -g: debug information for the debuggers RIDE drives. It adds sections and changes no code.
    bool debugInfo_ = false;
    // -masm=masm: on x86_64-windows, -g in the MASM spelling for GRIDE's masm, not the GNU one for clang
    bool masmDebug_ = false;
    static std::string workingDirectory();
    static std::string windowsClang();
    // -O0, -O1 or -O2: how hard the emitter optimizes what it writes.
    int optimize_ = 0;

    bool parseArguments(const std::vector<std::string> &arguments);
    void usage() const;

    std::string defaultRuntimeObject(const std::string &targetName) const;
    // The tms6747 target, on any host: asm6x on the assembly, and TI's lnk6x
    // over the objects and the runtime's, where CCS is.
    int finishTi(const std::string &assemblyPath, bool named);
    static std::vector<std::string> assemblyFilesIn(const std::string &directory);

    static void noteWindowsToolchain();
    static std::string stem(const std::string &path);

    static std::string leafOf(const std::string &path);
    static std::string directoryOf(const std::string &path);
    static bool readFile(const std::string &path, std::string &into);

    static std::vector<std::string> shalimarFilesIn(const std::string &directory);
    static bool looksLikeShalimar(const std::string &name);
    static bool writeFile(const std::string &path, const std::string &text);
    static int shell(const std::string &command);
};

}
