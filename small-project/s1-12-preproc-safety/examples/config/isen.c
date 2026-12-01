#include "kconfig.h"
s1: __is_defined(CONFIG_STATS)
s2: ____is_defined(__ARG_PLACEHOLDER_1)
s3: ____is_defined(__ARG_PLACEHOLDER_CONFIG_STATS)
s4: __take_second_arg(0, 1, 0)
s5: __take_second_arg(__ARG_PLACEHOLDER_CONFIG_STATS 1, 0)
s6: ___is_defined(CONFIG_STATS)
s7: IS_MODULE(CONFIG_STATS) IS_ENABLED(CONFIG_STATS) IS_BUILTIN(CONFIG_STATS)
