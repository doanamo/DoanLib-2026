cmake_minimum_required(VERSION 4.1)

# ============================================================================ #
#   Tests                                                                      #
# ============================================================================ #

set(TEST_SOURCE_FILES
  "memory.c"
  "string.c"
  "structs.c"
  "utility.c"
)

add_executable(DoanTests "main.c" ${TEST_SOURCE_FILES})
target_link_libraries(DoanTests PRIVATE DoanLib)
dn_target_setup(DoanTests)

#todo: Always enable asserts for Test in Release mode.

add_test(NAME "DoanTest.Memory" COMMAND DoanTests -memory)
add_test(NAME "DoanTest.String" COMMAND DoanTests -string)
add_test(NAME "DoanTest.Structs" COMMAND DoanTests -structs)
add_test(NAME "DoanTest.Utility" COMMAND DoanTests -utility)
