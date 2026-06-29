find_program(LLVM_LIT NAMES llvm-lit-18 llvm-lit lit lit.py
  PATHS "${LLVM_TOOLS_BINARY_DIR}" "/usr/lib/llvm-${LLVM_VERSION_MAJOR}/build/utils/lit"
  NO_DEFAULT_PATH)
find_program(LLVM_LIT NAMES llvm-lit-18 llvm-lit lit lit.py)
find_program(CLANG_TIDY_EXE NAMES clang-tidy-18 clang-tidy
  PATHS "${LLVM_TOOLS_BINARY_DIR}" "/usr/bin" "/usr/local/bin")

if(LLVM_LIT AND CLANG_TIDY_EXE)
  set(EO_MODULE_FILE "$<TARGET_FILE:EoTidyModule>")
  configure_file(lit.site.cfg.py.in lit.site.cfg.py.configured @ONLY)
  file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/lit.site.cfg.py"
       INPUT "${CMAKE_CURRENT_BINARY_DIR}/lit.site.cfg.py.configured")
  add_test(
    NAME eo-clang-tidy-lit
    COMMAND ${LLVM_LIT} -sv ${CMAKE_CURRENT_BINARY_DIR}
  )
else()
  message(WARNING "llvm-lit or clang-tidy not found; clang-tidy lit tests are disabled")
endif()
