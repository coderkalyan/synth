#include <fmt/format.h>
#include <memory>
#include <slang/analysis/AnalysisManager.h>
#include <slang/ast/Compilation.h>
#include <slang/driver/Driver.h>

#include "types.h"

static std::unique_ptr<slang::ast::Compilation>
parse(slang::driver::Driver &driver) {
    bool result = true;
    result = result && driver.parseAllSources();

    auto compilation = driver.createCompilation();
    driver.reportCompilation(*compilation, true);
    driver.runAnalysis(*compilation);
    const auto any_diagnostics = driver.reportDiagnostics(false);
    result = result && any_diagnostics;

    if (result) {
        return compilation;
    } else {
        return nullptr;
    }
}

int main(int argc, char **argv) {
    slang::driver::Driver driver;
    driver.addStandardArgs();
    std::optional<bool> show_help;
    driver.cmdLine.add("-h,--help", show_help, "Display available options");

    if (!driver.parseCommandLine(argc, argv)) {
        return 1;
    }
    if (show_help.value_or(false)) {
        fmt::print(
            "{}", driver.cmdLine.getHelpText("athena SystemVerilog simulator"));
        return 0;
    }
    if (!driver.processOptions()) {
        return 2;
    }

    const auto compilation = parse(driver);
    if (compilation == nullptr) {
        return 1;
    }

    return 0;
}
