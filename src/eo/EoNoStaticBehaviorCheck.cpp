#include "EoNoStaticBehaviorCheck.h"

#include "CheckConfig.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

using namespace clang::ast_matchers;

namespace clang::tidy::eo {

EoNoStaticBehaviorCheck::EoNoStaticBehaviorCheck(StringRef Name,
                                                 ClangTidyContext *Context)
    : ClangTidyCheck(Name, Context),
      IgnoredClassRegex(Options.get("IgnoredClassRegex", "^$")),
      IgnoredMethodRegex(Options.get("IgnoredMethodRegex", "^$")) {}

void EoNoStaticBehaviorCheck::storeOptions(ClangTidyOptions::OptionMap &Opts) {
  Options.store(Opts, "IgnoredClassRegex", IgnoredClassRegex);
  Options.store(Opts, "IgnoredMethodRegex", IgnoredMethodRegex);
}

void EoNoStaticBehaviorCheck::registerMatchers(MatchFinder *Finder) {
  Finder->addMatcher(
      cxxMethodDecl(isPublic(), unless(isImplicit()),
                    ofClass(cxxRecordDecl(isDefinition()).bind("class")))
          .bind("method"),
      this);
  Finder->addMatcher(cxxRecordDecl(isDefinition()).bind("record"), this);
}

static bool isAllStaticUtilityClass(const CXXRecordDecl &Record) {
  bool HasPublicStaticMethod = false;
  bool HasInstanceStateOrBehavior = false;

  for (const Decl *Member : Record.decls()) {
    if (const auto *Method = dyn_cast<CXXMethodDecl>(Member)) {
      if (isa<CXXConstructorDecl>(Method) || isa<CXXDestructorDecl>(Method) ||
          Method->isImplicit()) {
        continue;
      }
      if (Method->isStatic() && Method->getAccess() == AS_public) {
        HasPublicStaticMethod = true;
      } else if (!Method->isStatic()) {
        HasInstanceStateOrBehavior = true;
      }
    } else if (isa<FieldDecl>(Member)) {
      HasInstanceStateOrBehavior = true;
    }
  }

  return HasPublicStaticMethod && !HasInstanceStateOrBehavior;
}

void EoNoStaticBehaviorCheck::check(const MatchFinder::MatchResult &Result) {
  if (const auto *Method = Result.Nodes.getNodeAs<CXXMethodDecl>("method")) {
    const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("class");
    if (!Record || !Method->isStatic() || isIgnoredClass(IgnoredClassRegex, Record) ||
        isIgnoredMethod(IgnoredMethodRegex, Method) || !Method->getIdentifier()) {
      return;
    }
    diag(Method->getLocation(),
         "public static method %0 is procedural behavior; EO objects should be instantiated collaborators")
        << Method->getName();
    return;
  }

  const auto *Record = Result.Nodes.getNodeAs<CXXRecordDecl>("record");
  if (!Record || !Record->getIdentifier() || Record->isLambda() ||
      isIgnoredClass(IgnoredClassRegex, Record) || !isAllStaticUtilityClass(*Record)) {
    return;
  }
  diag(Record->getLocation(),
       "class %0 contains only static behavior; EO objects should model behavior as object collaboration")
      << Record->getName();
}

} // namespace clang::tidy::eo
