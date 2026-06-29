#include "EoNoGettersSettersCheck.h"

#include "CheckConfig.h"
#include "MutationUtils.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

using namespace clang::ast_matchers;

namespace clang::tidy::eo {

EoNoGettersSettersCheck::EoNoGettersSettersCheck(StringRef Name,
                                                 ClangTidyContext *Context)
    : ClangTidyCheck(Name, Context),
      IgnoredClassRegex(Options.get("IgnoredClassRegex", "^$")),
      IgnoredMethodRegex(Options.get("IgnoredMethodRegex", "^$")),
      TreatIsAsGetter(Options.get("TreatIsAsGetter", "false") == "true") {}

void EoNoGettersSettersCheck::storeOptions(ClangTidyOptions::OptionMap &Opts) {
  Options.store(Opts, "IgnoredClassRegex", IgnoredClassRegex);
  Options.store(Opts, "IgnoredMethodRegex", IgnoredMethodRegex);
  Options.store(Opts, "TreatIsAsGetter", TreatIsAsGetter);
}

void EoNoGettersSettersCheck::registerMatchers(MatchFinder *Finder) {
  Finder->addMatcher(
      cxxMethodDecl(isPublic(), unless(isImplicit()),
                    ofClass(cxxRecordDecl(isDefinition()).bind("class")))
          .bind("method"),
      this);
}

void EoNoGettersSettersCheck::check(const MatchFinder::MatchResult &Result) {
  const auto *Method = Result.Nodes.getNodeAs<CXXMethodDecl>("method");
  const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("class");
  if (!Method || !Record || Method->isStatic() || isa<CXXConstructorDecl>(Method) ||
      isa<CXXDestructorDecl>(Method) || isIgnoredClass(IgnoredClassRegex, Record) ||
      isIgnoredMethod(IgnoredMethodRegex, Method) || !Method->getIdentifier()) {
    return;
  }

  StringRef Name = Method->getName();
  if (Name.starts_with("get") || Name.starts_with("set") ||
      (TreatIsAsGetter && Name.starts_with("is"))) {
    diag(Method->getLocation(),
         "public method %0 exposes an object as data; EO objects should reveal behavior through contracts")
        << Name;
    return;
  }

  if (!Method->isConst() && Method->getNumParams() > 0 && mutatesThis(*Method)) {
    diag(Method->getLocation(),
         "public mutating method %0 behaves like a setter; EO objects should avoid direct state mutation APIs")
        << Name;
  }
}

} // namespace clang::tidy::eo
