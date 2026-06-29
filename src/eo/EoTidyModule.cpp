#include "EoContractsCheck.h"
#include "EoFinalOrAbstractCheck.h"
#include "EoImmutableObjectCheck.h"
#include "EoNameIsNotJobTitleCheck.h"
#include "EoNoGettersSettersCheck.h"
#include "EoNoStaticBehaviorCheck.h"
#include "clang-tidy/ClangTidyModule.h"
#include "clang-tidy/ClangTidyModuleRegistry.h"

namespace clang::tidy::eo {
namespace {

class EoTidyModule final : public ClangTidyModule {
public:
  void addCheckFactories(ClangTidyCheckFactories &CheckFactories) override {
    CheckFactories.registerCheck<EoNoGettersSettersCheck>("eo-no-getters-setters");
    CheckFactories.registerCheck<EoNoStaticBehaviorCheck>("eo-no-static-behavior");
    CheckFactories.registerCheck<EoImmutableObjectCheck>("eo-immutable-object");
    CheckFactories.registerCheck<EoFinalOrAbstractCheck>("eo-final-or-abstract");
    CheckFactories.registerCheck<EoContractsCheck>("eo-contracts");
    CheckFactories.registerCheck<EoNameIsNotJobTitleCheck>("eo-name-is-not-job-title");
  }
};

} // namespace
} // namespace clang::tidy::eo

static clang::tidy::ClangTidyModuleRegistry::Add<clang::tidy::eo::EoTidyModule>
    X("eo-module", "Elegant Objects checks for C++.");

volatile int EoTidyModuleAnchorSource = 0;
