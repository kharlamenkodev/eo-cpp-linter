#include "EoNameIsNotJobTitleCheck.h"

#include "CheckConfig.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"
#include "llvm/ADT/SmallVector.h"

using namespace clang::ast_matchers;

namespace clang::tidy::eo {

EoNameIsNotJobTitleCheck::EoNameIsNotJobTitleCheck(StringRef Name,
                                                   ClangTidyContext *Context)
    : ClangTidyCheck(Name, Context),
      IgnoredClassRegex(Options.get("IgnoredClassRegex", "^$")),
      ForbiddenSuffixes(Options.get("ForbiddenSuffixes",
                                    "er,or,Manager,Service,Controller,Factory,Helper,Utils")) {}

void EoNameIsNotJobTitleCheck::storeOptions(ClangTidyOptions::OptionMap &Opts) {
  Options.store(Opts, "IgnoredClassRegex", IgnoredClassRegex);
  Options.store(Opts, "ForbiddenSuffixes", ForbiddenSuffixes);
}

void EoNameIsNotJobTitleCheck::registerMatchers(MatchFinder *Finder) {
  Finder->addMatcher(cxxRecordDecl(isDefinition()).bind("record"), this);
}

void EoNameIsNotJobTitleCheck::check(const MatchFinder::MatchResult &Result) {
  const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("record");
  if (!Record || !Record->getIdentifier() || Record->isLambda() ||
      isIgnoredClass(IgnoredClassRegex, Record)) {
    return;
  }

  SmallVector<StringRef, 16> Suffixes;
  StringRef(ForbiddenSuffixes).split(Suffixes, ",", -1, false);
  StringRef Name = Record->getName();
  StringRef MatchedSuffix;
  for (StringRef Suffix : Suffixes) {
    Suffix = Suffix.trim();
    if (!Suffix.empty() && Name.ends_with(Suffix) &&
        Suffix.size() > MatchedSuffix.size()) {
      MatchedSuffix = Suffix;
    }
  }
  if (!MatchedSuffix.empty()) {
    diag(Record->getLocation(),
         "class name %0 ends with job-title suffix %1; EO names should describe what the object is")
        << Name << MatchedSuffix;
  }
}

} // namespace clang::tidy::eo
