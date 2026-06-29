#pragma once

#include <string>

#include "clang-tidy/ClangTidyCheck.h"

namespace clang::tidy::eo {

class EoNoStaticBehaviorCheck final : public ClangTidyCheck {
public:
  EoNoStaticBehaviorCheck(StringRef Name, ClangTidyContext *Context);
  void registerMatchers(ast_matchers::MatchFinder *Finder) override;
  void check(const ast_matchers::MatchFinder::MatchResult &Result) override;
  void storeOptions(ClangTidyOptions::OptionMap &Opts) override;

private:
  std::string IgnoredClassRegex;
  std::string IgnoredMethodRegex;
};

} // namespace clang::tidy::eo
