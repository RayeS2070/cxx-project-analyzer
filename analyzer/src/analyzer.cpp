#include <analyzer/analyzer.hpp>

#include <clang/AST/Decl.h>
#include <clang/AST/DeclCXX.h>
#include <clang/AST/RecursiveASTVisitor.h>
#include <clang/ASTMatchers/ASTMatchFinder.h>
#include <clang/ASTMatchers/ASTMatchers.h>
// Declares clang::SyntaxOnlyAction.
#include <clang/Frontend/FrontendActions.h>
#include <clang/Tooling/CommonOptionsParser.h>
#include <clang/Tooling/Tooling.h>
// Declares llvm::cl::extrahelp.
#include <fmt/base.h>
#include <llvm/Support/CommandLine.h>

#include <fmt/format.h>

namespace cxxa {

using clang::tooling::ClangTool;
using clang::tooling::CommonOptionsParser;

namespace {
using namespace clang;
using namespace clang::ast_matchers;
StatementMatcher LoopMatcher =
    forStmt(hasLoopInit(declStmt(hasSingleDecl(
                varDecl(hasInitializer(integerLiteral(equals(0))))))))
        .bind("forLoop");

class LoopPrinter : public MatchFinder::MatchCallback {
 public:
  void run(const MatchFinder::MatchResult &Result) override {
    if (const ForStmt *FS = Result.Nodes.getNodeAs<clang::ForStmt>("forLoop")) {
      FS->dump();
    }
  }
};

// Apply a custom category to all command-line options so that they are the
// only ones displayed.
static llvm::cl::OptionCategory MyToolCategory("my-tool options");

// CommonOptionsParser declares HelpMessage with a description of the common
// command-line options related to the compilation database and input files.
// It's nice to have this help message in all tools.
static llvm::cl::extrahelp CommonHelp(CommonOptionsParser::HelpMessage);

// A help message for this specific tool can be added afterwards.
static llvm::cl::extrahelp MoreHelp("\nMore help text...\n");

class FindNamedClassVisitor
    : public RecursiveASTVisitor<FindNamedClassVisitor> {
 public:
  explicit FindNamedClassVisitor(ASTContext *Context) : Context(Context) {}

  bool VisitCXXRecordDecl(CXXRecordDecl *Declaration) {
    auto FullLocation = Context->getFullLoc(Declaration->getBeginLoc());
    if (FullLocation.isValid())
      fmt::println("Found declaration of {} at {} : {}",
                   Declaration->getQualifiedNameAsString(),
                   FullLocation.getSpellingLineNumber(),
                   FullLocation.getSpellingColumnNumber());

    return true;
  }

  bool VisitFunctionDecl(FunctionDecl *Declaration) {
    auto FullLocation = Context->getFullLoc(Declaration->getBeginLoc());
    if (FullLocation.isValid())
      fmt::println("Found function declaration of {} at {} : {}",
                   Declaration->getQualifiedNameAsString(),
                   FullLocation.getSpellingLineNumber(),
                   FullLocation.getSpellingColumnNumber());
    return true;
  }

 private:
  ASTContext *Context;
};

class FindNamedClassConsumer : public clang::ASTConsumer {
 public:
  explicit FindNamedClassConsumer(ASTContext *Context) : Visitor(Context) {}

  void HandleTranslationUnit(clang::ASTContext &Context) override {
    Visitor.TraverseDecl(Context.getTranslationUnitDecl());
  }

 private:
  FindNamedClassVisitor Visitor;
};

class FindNamedClassAction : public clang::ASTFrontendAction {
 public:
  std::unique_ptr<clang::ASTConsumer> CreateASTConsumer(
      clang::CompilerInstance &Compiler,
      [[maybe_unused]] llvm::StringRef InFile) override {
    return std::make_unique<FindNamedClassConsumer>(&Compiler.getASTContext());
  }
};
}  // namespace

//===--- SingletonFinder.cpp - Find Singleton Pattern Usages -------------===//
//
// This tool uses LibTooling and ASTMatchers to find definitions and usages
// of the Singleton pattern in C++ codebases.
//
//===----------------------------------------------------------------------===//

namespace {

/// Command-line option category for the singleton-finder tool.
// static llvm::cl::OptionCategory MyToolCategory("singleton-finder options");

/// Callback invoked on each matched singleton class definition.
class SingletonDefCallback
    : public clang::ast_matchers::MatchFinder::MatchCallback {
 public:
  void run(
      const clang::ast_matchers::MatchFinder::MatchResult &Result) override;
};

/// Callback invoked on each matched singleton getInstance() usage.
class SingletonUseCallback
    : public clang::ast_matchers::MatchFinder::MatchCallback {
 public:
  void run(
      const clang::ast_matchers::MatchFinder::MatchResult &Result) override;
};

/**
 * @brief Create a matcher that identifies Singleton class definitions.
 *
 * The matcher looks for:
 *  - a CXXRecordDecl (class/struct),
 *  - with a private (or protected) constructor,
 *  - a static method named "getInstance",
 *  - a static variable named "instance".
 *
 * @return clang::ast_matchers::DeclarationMatcher
 */
clang::ast_matchers::DeclarationMatcher createSingletonDefinitionMatcher() {
  using namespace clang::ast_matchers;
  return cxxRecordDecl(
             hasMethod(
                 cxxMethodDecl(hasName("getInstance"), isStaticStorageClass())),
             has(cxxConstructorDecl(anyOf(isPrivate(), isProtected()))),
             has(varDecl(hasName("instance"), isStaticStorageClass())))
      .bind("singletonClass");
}

/**
 * @brief Create a matcher that identifies calls to singleton getInstance().
 *
 * The matcher looks for:
 *  - a callExpr whose callee is a static method "getInstance"
 *    of a class that also matches the singleton definition matcher.
 *
 * @return clang::ast_matchers::StatementMatcher
 */
clang::ast_matchers::StatementMatcher createSingletonUseMatcher() {
  using namespace clang::ast_matchers;
  // Reuse the definition matcher to ensure we refer to the same class.
  DeclarationMatcher singletonClass = createSingletonDefinitionMatcher();
  return callExpr(callee(cxxMethodDecl(hasName("getInstance"),
                                       isStaticStorageClass(),
                                       ofClass(singletonClass))))
      .bind("singletonCall");
}

/**
 * @brief Entry point for running the singleton-finder tool.
 *
 * Parses command-line arguments, sets up matchers and callbacks,
 * and runs the ClangTool over the specified source files.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line argument strings.
 * @return 0 on success, nonzero on error.
 */
int runSingletonFinder(int argc, const char **argv) {
  using namespace clang;
  using namespace clang::tooling;
  using namespace clang::ast_matchers;

  // Parse command-line options.
  auto ExpectedParser = CommonOptionsParser::create(argc, argv, MyToolCategory);
  if (!ExpectedParser) {
    llvm::errs() << ExpectedParser.takeError();
    return 1;
  }
  CommonOptionsParser &OptionsParser = *ExpectedParser;

  // Set up the ClangTool.
  ClangTool Tool(OptionsParser.getCompilations(),
                 OptionsParser.getSourcePathList());

  // Create matchers.
  DeclarationMatcher defMatcher = createSingletonDefinitionMatcher();
  StatementMatcher useMatcher = createSingletonUseMatcher();

  // Set up the match finder and callbacks.
  MatchFinder Finder;
  SingletonDefCallback DefCb;
  SingletonUseCallback UseCb;
  Finder.addMatcher(defMatcher, &DefCb);
  Finder.addMatcher(useMatcher, &UseCb);

  // Run the tool.
  return Tool.run(newFrontendActionFactory(&Finder).get());
}

//===----------------------------------------------------------------------===//
// Implementation of callbacks
//===----------------------------------------------------------------------===//

void SingletonDefCallback::run(
    const clang::ast_matchers::MatchFinder::MatchResult &Result) {
  const clang::CXXRecordDecl *RD =
      Result.Nodes.getNodeAs<clang::CXXRecordDecl>("singletonClass");
  if (!RD || RD->isImplicit()) return;

  const clang::SourceManager &SM = *Result.SourceManager;
  clang::SourceLocation Loc = RD->getLocation();
  llvm::outs() << "Found singleton definition: '" << RD->getNameAsString()
               << "' at " << SM.getFilename(Loc) << ":"
               << SM.getSpellingLineNumber(Loc) << "\n";
}

void SingletonUseCallback::run(
    const clang::ast_matchers::MatchFinder::MatchResult &Result) {
  const clang::CallExpr *Call =
      Result.Nodes.getNodeAs<clang::CallExpr>("singletonCall");
  const clang::CXXRecordDecl *RD =
      Result.Nodes.getNodeAs<clang::CXXRecordDecl>("singletonClass");
  if (!Call || !RD) return;

  const clang::SourceManager &SM = *Result.SourceManager;
  clang::SourceLocation Loc = Call->getExprLoc();
  llvm::outs() << "Singleton use: '" << RD->getNameAsString() << "' at "
               << SM.getFilename(Loc) << ":" << SM.getSpellingLineNumber(Loc)
               << "\n";
}

}  // namespace

auto Run(std::span<const char *> argv) -> int {
  clang::tooling::runToolOnCode(std::make_unique<FindNamedClassAction>(), {R"(
    // clang-format off
namespace n {
namespace m { class C {}; 
}
struct Foo {};
}

class Singleton {
  Singleton() = default;

 public:
  Singleton &getInstance() {
    static Singleton instance;
    return instance;
  }
};

int main() {
    return 0;
}
    // clang-format on
        )"});

  auto argc = static_cast<int>(argv.size());
  auto ExpectedParser =
      CommonOptionsParser::create(argc, argv.data(), MyToolCategory);
  if (!ExpectedParser) {
    // Fail gracefully for unsupported options.
    llvm::errs() << ExpectedParser.takeError();
    return 1;
  }
  CommonOptionsParser &OptionsParser = ExpectedParser.get();
  ClangTool Tool(OptionsParser.getCompilations(),
                 OptionsParser.getSourcePathList());

  LoopPrinter Printer;
  MatchFinder Finder;
  Finder.addMatcher(LoopMatcher, &Printer);

  std::ignore = runSingletonFinder(argc, argv.data());
  return Tool.run(clang::tooling::newFrontendActionFactory(&Finder).get());
}

}  // namespace cxxa
