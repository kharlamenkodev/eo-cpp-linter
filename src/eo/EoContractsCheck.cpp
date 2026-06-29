#include "EoContractsCheck.h"

#include "CheckConfig.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

using namespace clang::ast_matchers;

namespace clang::tidy::eo {

EoContractsCheck::EoContractsCheck(StringRef Name, ClangTidyContext *Context)
    : ClangTidyCheck(Name, Context),
      IgnoredClassRegex(Options.get("IgnoredClassRegex", "^$")),
      IgnoredMethodRegex(Options.get("IgnoredMethodRegex", "^$")) {}

void EoContractsCheck::storeOptions(ClangTidyOptions::OptionMap &Opts) {
  Options.store(Opts, "IgnoredClassRegex", IgnoredClassRegex);
  Options.store(Opts, "IgnoredMethodRegex", IgnoredMethodRegex);
}

void EoContractsCheck::registerMatchers(MatchFinder *Finder) {
  Finder->addMatcher(
      cxxMethodDecl(isPublic(), unless(isImplicit()),
                    ofClass(cxxRecordDecl(isDefinition()).bind("class")))
          .bind("method"),
      this);
}

void EoContractsCheck::check(const MatchFinder::MatchResult &Result) {
  const auto *Method = Result.Nodes.getNodeAs<CXXMethodDecl>("method");
  const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("class");
  if (!Method || !Record || Record->isAbstract() ||
      isIgnoredClass(IgnoredClassRegex, Record) ||
      isIgnoredMethod(IgnoredMethodRegex, Method) ||
      Method->isStatic() || Method->getOverloadedOperator() != OO_None ||
      isa<CXXConstructorDecl>(Method) || isa<CXXDestructorDecl>(Method) ||
      isa<CXXConversionDecl>(Method) || Method->isDeleted() ||
      Method->size_overridden_methods() != 0 || !Method->getIdentifier()) {
    return;
  }
  diag(Method->getLocation(),
       "public method %0 is not declared by an inherited contract; EO behavior should enter through interfaces")
      << Method->getName();
}

} // namespace clang::tidy::eo
