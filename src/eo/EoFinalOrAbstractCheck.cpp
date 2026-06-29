#include "EoFinalOrAbstractCheck.h"

#include "CheckConfig.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

using namespace clang::ast_matchers;

namespace clang::tidy::eo {

EoFinalOrAbstractCheck::EoFinalOrAbstractCheck(StringRef Name,
                                               ClangTidyContext *Context)
    : ClangTidyCheck(Name, Context),
      IgnoredClassRegex(Options.get("IgnoredClassRegex", "^$")) {}

void EoFinalOrAbstractCheck::storeOptions(ClangTidyOptions::OptionMap &Opts) {
  Options.store(Opts, "IgnoredClassRegex", IgnoredClassRegex);
}

void EoFinalOrAbstractCheck::registerMatchers(MatchFinder *Finder) {
  Finder->addMatcher(cxxRecordDecl(isDefinition()).bind("record"), this);
}

void EoFinalOrAbstractCheck::check(const MatchFinder::MatchResult &Result) {
  const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("record");
  if (!Record || !Record->getIdentifier() || Record->isLambda() ||
      Record->isUnion() || Record->isAbstract() || Record->hasAttr<FinalAttr>() ||
      isIgnoredClass(IgnoredClassRegex, Record)) {
    return;
  }
  diag(Record->getLocation(),
       "concrete class %0 is neither final nor abstract; EO inheritance should be explicit")
      << Record->getName();
}

} // namespace clang::tidy::eo
