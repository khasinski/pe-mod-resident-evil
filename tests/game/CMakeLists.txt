# The readers' own tests on made-up files, run through the add-on as the game runs it. Built by the game:
#   cmake -S parasite-eve-pc -B build -DPE_MODS=ON -DBUILD_TESTING=ON -DPE_TEST_ADDON_SOURCE=<this repository>
#   ctest --test-dir build -R '^mod-addon-'
# through_addon.c defines the readers the tests name as the add-on's. Two or three tests also look at a decoder's
# parts, so its source is linked too, with its own readers renamed out of the way.
get_filename_component(addon "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
set(mods ${PROJECT_SOURCE_DIR}/mods)
set(core)
foreach(source IN LISTS pe_import_sources)
    if(source MATCHES "^import/world/" AND EXISTS ${addon}/sdk/${source})
        list(APPEND core ${addon}/sdk/${source})      # the room code as the add-on has it
    else()
        list(APPEND core ${mods}/${source})
    endif()
endforeach()
file(GLOB sources CONFIGURE_DEPENDS ${addon}/src/*/*.c ${addon}/src/*/world/*.c)
list(FILTER sources EXCLUDE REGEX "/(pe_src_[a-z0-9]+)/\\1\\.c$|_world\\.c$")
file(GLOB headers ${addon}/src/*/*.h)
set(names)
foreach(header IN LISTS headers)
    file(READ ${header} text)
    string(REGEX MATCHALL "g_(re[123]|dc1)_[a-z0-9_]+_(ps1|pc)" found "${text}")
    list(APPEND names ${found})
endforeach()
list(REMOVE_DUPLICATES names)
set(rename)
set(rows)
foreach(name IN LISTS names)
    list(APPEND rename ${name}=native_${name})
    string(APPEND rows "READER(${name})\n")
endforeach()
file(CONFIGURE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/readers.inc CONTENT "@rows@" @ONLY)
set(dirs ${addon}/src/pe_src_re1 ${addon}/src/pe_src_re2 ${addon}/src/pe_src_re3 ${addon}/src/pe_src_dc1 ${addon}/src/play ${addon}/sdk/import/world
    ${mods}/host ${mods}/import/core ${mods}/import/world ${mods}/import/addon ${mods}/import/targets/pe1 ${PROJECT_SOURCE_DIR}/include)
add_library(addon-readers-native OBJECT ${sources})
target_include_directories(addon-readers-native PRIVATE ${dirs})
target_compile_definitions(addon-readers-native PRIVATE ${rename})
foreach(test import re1 re3 re3_enemy dc1 seq xa mdec rdt)
    string(REPLACE _ - name addon-${test})
    pe_feature_test(${name} ${CMAKE_CURRENT_LIST_DIR}/${test}.c ${CMAKE_CURRENT_LIST_DIR}/through_addon.c ${core}
        ${mods}/import/addon/pe_imp_addon.c $<TARGET_OBJECTS:addon-readers-native> $<TARGET_OBJECTS:pe-wamr>
        ${PROJECT_SOURCE_DIR}/src/overlays/mdec_diag/vlc_build.c)
    target_include_directories(test-mod-${name} PRIVATE ${dirs} ${CMAKE_CURRENT_BINARY_DIR}
        $<TARGET_PROPERTY:pe-wamr,INTERFACE_INCLUDE_DIRECTORIES>)
    set_tests_properties(mod-${name} PROPERTIES
        ENVIRONMENT "PE_TEST_DIR=${CMAKE_CURRENT_BINARY_DIR};PE_ADDON=${addon}/build/resident-evil.pemod")
endforeach()
