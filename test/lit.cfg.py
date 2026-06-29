import lit.formats

config.name = "eo-clang-tidy"
config.test_format = lit.formats.ShTest(True)
config.suffixes = [".cpp"]
config.test_source_root = os.path.dirname(__file__)
config.test_exec_root = config.eo_test_exec_root
config.substitutions.append(("%clang_tidy", config.clang_tidy))
config.substitutions.append(("%eo_module", config.eo_module))
