add_clang_library(EoTidyModule MODULE
  EoContractsCheck.cpp
  EoFinalOrAbstractCheck.cpp
  EoImmutableObjectCheck.cpp
  EoNameIsNotJobTitleCheck.cpp
  EoNoGettersSettersCheck.cpp
  EoNoStaticBehaviorCheck.cpp
  EoTidyModule.cpp
  MutationUtils.cpp

  LINK_LIBS
  clangAST
  clangASTMatchers
  clangBasic
  clangLex
  clangTidy
  clangTidyUtils
  )

clang_target_link_libraries(EoTidyModule
  PRIVATE
  clangAST
  clangASTMatchers
  clangBasic
  clangLex
  clangTidy
  clangTidyUtils
  )
