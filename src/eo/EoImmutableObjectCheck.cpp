#include "EoImmutableObjectCheck.h"

#include "CheckConfig.h"
#include "MutationUtils.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

using namespace clang::ast_matchers;

namespace clang::tidy::eo {

EoImmutableObjectCheck::EoImmutableObjectCheck(StringRef Name,
                                               ClangTidyContext *Context)
    : ClangTidyCheck(Name, Context),
      IgnoredClassRegex(Options.get("IgnoredClassRegex", "^$")),
      IgnoredMethodRegex(Options.get("IgnoredMethodRegex", "^$")) {}

void EoImmutableObjectCheck::storeOptions(ClangTidyOptions::OptionMap &Opts) {
  Options.store(Opts, "IgnoredClassRegex", IgnoredClassRegex);
  Options.store(Opts, "IgnoredMethodRegex", IgnoredMethodRegex);
}

void EoImmutableObjectCheck::registerMatchers(MatchFinder *Finder) {
  Finder->addMatcher(
      fieldDecl(hasParent(cxxRecordDecl(isDefinition()).bind("class"))).bind("field"),
      this);
  Finder->addMatcher(
      cxxMethodDecl(isPublic(), unless(isImplicit()),
                    ofClass(cxxRecordDecl(isDefinition()).bind("class")))
          .bind("method"),
      this);
}

void EoImmutableObjectCheck::check(const MatchFinder::MatchResult &Result) {
  const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("class");
  if (!Record || isIgnoredClass(IgnoredClassRegex, Record)) {
    return;
  }

  if (const auto *Field = Result.Nodes.getNodeAs<FieldDecl>("field")) {
    if (Field->getAccess() == AS_private && !Field->getType().isConstQualified() &&
        !Field->getType()->isReferenceType()) {
      diag(Field->getLocation(),
           "private field %0 is mutable state; EO objects should prefer immutable attributes")
          << Field->getName();
    }
    return;
  }

  const auto *Method = Result.Nodes.getNodeAs<CXXMethodDecl>("method");
  if (!Method || Method->isStatic() || isa<CXXConstructorDecl>(Method) || isa<CXXDestructorDecl>(Method) ||
      isIgnoredMethod(IgnoredMethodRegex, Method) || Method->isConst() ||
      Method->isDeleted() || !mutatesThis(*Method) || !Method->getIdentifier()) {
    return;
  }
  diag(Method->getLocation(),
       "public method %0 mutates object state; EO objects should expose immutable behavior")
      << Method->getName();
}

} // namespace clang::tidy::eo
