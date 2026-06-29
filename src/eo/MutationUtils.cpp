#include "MutationUtils.h"

#include "clang/AST/Expr.h"
#include "clang/AST/ExprCXX.h"
#include "clang/AST/RecursiveASTVisitor.h"

namespace clang::tidy::eo {
namespace {

class ThisMutationVisitor : public RecursiveASTVisitor<ThisMutationVisitor> {
public:
  bool VisitBinaryOperator(BinaryOperator *Op) {
    if (Op && Op->isAssignmentOp() && refersToThisField(Op->getLHS())) {
      Mutates = true;
    }
    return !Mutates;
  }

  bool VisitUnaryOperator(UnaryOperator *Op) {
    if (!Op) {
      return true;
    }
    if ((Op->isIncrementDecrementOp()) &&
        refersToThisField(Op->getSubExpr())) {
      Mutates = true;
    }
    return !Mutates;
  }

  bool VisitCXXOperatorCallExpr(CXXOperatorCallExpr *Call) {
    if (!Call || Call->getNumArgs() == 0) {
      return true;
    }
    OverloadedOperatorKind Op = Call->getOperator();
    if ((Op == OO_Equal || Op == OO_PlusEqual || Op == OO_MinusEqual ||
         Op == OO_StarEqual || Op == OO_SlashEqual || Op == OO_PercentEqual ||
         Op == OO_PlusPlus || Op == OO_MinusMinus) &&
        refersToThisField(Call->getArg(0))) {
      Mutates = true;
    }
    return !Mutates;
  }

  bool foundMutation() const { return Mutates; }

private:
  bool refersToThisField(const Expr *Expression) const {
    if (!Expression) {
      return false;
    }
    Expression = Expression->IgnoreParenImpCasts();

    if (const auto *Member = dyn_cast<MemberExpr>(Expression)) {
      if (!isa<FieldDecl>(Member->getMemberDecl())) {
        return false;
      }
      const Expr *Base = Member->getBase();
      return !Base || isa<CXXThisExpr>(Base->IgnoreParenImpCasts());
    }

    if (const auto *Unary = dyn_cast<UnaryOperator>(Expression)) {
      return refersToThisField(Unary->getSubExpr());
    }

    if (const auto *Array = dyn_cast<ArraySubscriptExpr>(Expression)) {
      return refersToThisField(Array->getBase());
    }

    if (const auto *Call = dyn_cast<CXXOperatorCallExpr>(Expression)) {
      if (Call->getOperator() == OO_Subscript && Call->getNumArgs() > 0) {
        return refersToThisField(Call->getArg(0));
      }
    }

    return false;
  }

  bool Mutates = false;
};

} // namespace

bool mutatesThis(const CXXMethodDecl &Method) {
  const Stmt *Body = Method.getBody();
  if (!Body) {
    return false;
  }
  ThisMutationVisitor Visitor;
  Visitor.TraverseStmt(const_cast<Stmt *>(Body));
  return Visitor.foundMutation();
}

} // namespace clang::tidy::eo
