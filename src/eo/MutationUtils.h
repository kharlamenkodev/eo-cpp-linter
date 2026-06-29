#pragma once

#include "clang/AST/DeclCXX.h"

namespace clang::tidy::eo {

bool mutatesThis(const CXXMethodDecl &Method);

} // namespace clang::tidy::eo
