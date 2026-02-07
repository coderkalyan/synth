#include <fmt/format.h>
#include <memory>
#include <slang/analysis/AnalysisManager.h>
#include <slang/ast/Compilation.h>
#include <slang/ast/Expression.h>
#include <slang/ast/symbols/InstanceSymbols.h>
#include <slang/ast/types/AllTypes.h>

#include "slang/ast/ASTSerializer.h"
#include "slang/ast/Compilation.h"
#include "slang/ast/SemanticFacts.h"
#include "slang/syntax/AllSyntax.h"
#include <slang/ast/ASTVisitor.h>
#include <slang/driver/Driver.h>
#include <slang/syntax/AllSyntax.h>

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

struct LogicNode {
    enum class Kind {
        literal,
        var,
        binding,
        unary,
        binary,
    };

    const Kind kind;
};

struct ProcessVisitor
    : public slang::ast::ASTVisitor<ProcessVisitor, true, false> {
    void handle(const slang::ast::BlockStatement &block) {
        if (block.blockKind != slang::ast::StatementBlockKind::Sequential) {
            fmt::println(stderr,
                         "error: cannot synthesize non-sequential block");
            return;
        }

        block.visitStmts(*this);
    }

    void handle(const slang::ast::ExpressionStatement &statement) {
        const auto &expression = statement.expr;

        using Kind = slang::ast::ExpressionKind;
        switch (expression.kind) {
        case Kind::Assignment: {
            const auto &assignment =
                expression.as<slang::ast::AssignmentExpression>();

            // TODO: Not sure how to handle this yet.
            if (assignment.isLValueArg()) {
                fmt::println(stderr,
                             "error: cannot synthesize lvalue arg assignment");
                return;
            }

            // TODO: This hasn't been implemented yet.
            if (assignment.isNonBlocking()) {
                fmt::println(
                    stderr,
                    "error: non blocking assignments not yet implemented");
                return;
            }

            // TODO: This hasn't been implemented yet.
            if (assignment.isCompound()) {
                fmt::println(stderr,
                             "error: compound assignments not yet implemented");
                return;
            }

            assert(assignment.isBlocking());
            assert(!assignment.isCompound());

            if (assignment.op.has_value()) {
                fmt::println("assignment {}",
                             std::to_underlying(assignment.op.value()));
            } else {
                fmt::println("assignment no op {}",
                             assignment.right().syntax->toString());
            }
        } break;
        default:
            fmt::println("unexpected expression {}",
                         std::to_underlying(expression.kind));
        }
    }
};

struct Visitor : public slang::ast::ASTVisitor<Visitor, true, true> {
    void handle(const slang::ast::ProceduralBlockSymbol &block_symbol) {
        const auto &body = block_symbol.getBody();
        ProcessVisitor proc;
        body.visit(proc);
    }
};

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

    Visitor visitor;
    compilation.get()->getRoot().visit(visitor);

    return 0;
}
