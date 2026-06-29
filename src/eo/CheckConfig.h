#pragma once

#include "clang/AST/DeclCXX.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/Support/Regex.h"

namespace clang::tidy::eo {

inline bool matchesConfiguredRegex(llvm::StringRef Pattern, llvm::StringRef Value) {
  if (Pattern.empty() || Pattern == "^$") {
    return false;
  }
  return llvm::Regex(Pattern).match(Value);
}

inline bool isIgnoredClass(llvm::StringRef Pattern, const CXXRecordDecl *Record) {
  if (!Record || !Record->getIdentifier()) {
    return false;
  }
  return matchesConfiguredRegex(Pattern, Record->getName());
}

inline bool isIgnoredMethod(llvm::StringRef Pattern, const CXXMethodDecl *Method) {
  if (!Method || !Method->getIdentifier()) {
    return false;
  }
  return matchesConfiguredRegex(Pattern, Method->getName());
}

} // namespace clang::tidy::eo
