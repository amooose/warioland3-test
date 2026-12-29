cmake_minimum_required(VERSION 3.16)
project(wl3 C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
# The C++ modules (src/native)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

find_package(SDL2 REQUIRED)

set(REPO_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(SYM ${REPO_ROOT}/warioland3.sym)

# The port runs on the original Wario Land 3 ROM. For development it's
# built from the disassembly (WL3_BUILD_ROM, the default; needs RGBDS),
# which also regenerates the label and constant headers. Without it, the
# build uses the copies committed in port/generated and needs nothing from
# the disassembly; point WL3_ROM at your own ROM to run the tests.
#
# Set RGBDS to the directory containing rgbasm etc. if they're not on the
# PATH, e.g. -DRGBDS=/opt/rgbds/
set(RGBDS "" CACHE STRING "RGBDS install prefix (with trailing slash), if not on PATH")
option(WL3_BUILD_ROM "Build the ROM from the disassembly as part of the port build" ON)
set(WL3_ROM "" CACHE FILEPATH "Your Wario Land 3 ROM, when not building it (WL3_BUILD_ROM=OFF)")
if(WL3_BUILD_ROM)
	set(ROM ${REPO_ROOT}/warioland3.gbc)
	find_program(WL3_MAKE NAMES make gmake)
	if(NOT WL3_MAKE)
		message(FATAL_ERROR
			"Building the ROM needs GNU make (and RGBDS). On Windows, build from an "
			"MSYS2 UCRT64 shell (see port/README.md), or configure with "
			"-DWL3_BUILD_ROM=OFF and run the port on your own ROM.")
	endif()
	add_custom_target(rom ALL
		COMMAND ${WL3_MAKE} -C ${REPO_ROOT} warioland3.gbc RGBDS=${RGBDS}
		BYPRODUCTS ${ROM} ${SYM}
		COMMENT "Building warioland3.gbc from the disassembly"
		USES_TERMINAL)
else()
	set(ROM ${WL3_ROM})
endif()

# Code generator: symbol constants, the symbol table and the ported routine
# table. When cross-compiling, point WL3_GEN at a generator built for the host.
set(WL3_GEN "" CACHE FILEPATH "Prebuilt tools/gen.c executable (for cross-compiling)")
if(WL3_GEN)
	set(GEN_CMD ${WL3_GEN})
else()
	add_executable(wl3_gen tools/gen.c src/sha1.c)
	set(GEN_CMD wl3_gen)
endif()

set(GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${GEN_DIR})

# What the port takes from the disassembly: its labels (syms.h, sym_table.c)
# and constants (constants.h).
set(COMMITTED_GEN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/generated)
set(DISASM_GENERATED syms.h sym_table.c constants.h asset_catalog.cpp)
if(WL3_BUILD_ROM)
	set(DISASM_GEN_DIR ${GEN_DIR})
	add_custom_command(
		OUTPUT ${GEN_DIR}/syms.h
		COMMAND ${GEN_CMD} syms ${SYM} ${ROM} ${GEN_DIR}/syms.h
		DEPENDS ${GEN_CMD} ${SYM} ${ROM}
		COMMENT "Generating syms.h from warioland3.sym")
	add_custom_command(
		OUTPUT ${GEN_DIR}/sym_table.c
		COMMAND ${GEN_CMD} symtab ${SYM} ${GEN_DIR}/sym_table.c
		DEPENDS ${GEN_CMD} ${SYM}
		COMMENT "Generating sym_table.c from warioland3.sym")

	# Constants: let rgbasm evaluate everything in src/includes.asm and dump it.
	find_program(WL3_RGBASM NAMES rgbasm HINTS ${RGBDS} REQUIRED)
	file(GLOB ASM_CONSTANT_SOURCES CONFIGURE_DEPENDS
		${REPO_ROOT}/src/includes.asm ${REPO_ROOT}/src/charmaps.asm
		${REPO_ROOT}/src/constants/* ${REPO_ROOT}/src/macros/*)
	file(WRITE ${GEN_DIR}/empty.asm "")
	add_custom_command(
		OUTPUT ${GEN_DIR}/constants.h
		COMMAND ${WL3_RGBASM} -P includes.asm -I ${REPO_ROOT}/src/
			-s equ:${GEN_DIR}/constants.asm -o ${GEN_DIR}/constants.o ${GEN_DIR}/empty.asm
		COMMAND ${GEN_CMD} consts ${GEN_DIR}/constants.asm ${GEN_DIR}/constants.h
		DEPENDS ${GEN_CMD} ${ASM_CONSTANT_SOURCES}
		COMMENT "Generating constants.h from the disassembly's constants")

	# After changing labels or constants in the asm, refresh the committed
	# copies: cmake --build build --target update_generated
	set(UPDATE_COMMANDS)
	foreach(f ${DISASM_GENERATED})
		list(APPEND UPDATE_COMMANDS COMMAND ${CMAKE_COMMAND} -E copy_if_different
			${GEN_DIR}/${f} ${COMMITTED_GEN_DIR}/${f})
	endforeach()
	add_custom_target(update_generated ${UPDATE_COMMANDS}
		DEPENDS ${GEN_DIR}/syms.h ${GEN_DIR}/sym_table.c ${GEN_DIR}/constants.h
			${GEN_DIR}/asset_catalog.cpp
		COMMENT "Copying the generated headers to port/generated")
else()
	set(DISASM_GEN_DIR ${COMMITTED_GEN_DIR})
endif()

# The game (src/native)
file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/native/*.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/src/coop/*.cpp) # and playing it together

# What the ROM's data is, for the assets' files (src/assets/catalog.hpp)
if(WL3_BUILD_ROM)
	add_executable(wl3_catalog tools/catalog.cpp)
	add_custom_command(
		OUTPUT ${GEN_DIR}/asset_catalog.cpp
		COMMAND wl3_catalog ${REPO_ROOT} ${SYM} ${REPO_ROOT}/warioland3.map ${ROM} ${GEN_DIR}/asset_catalog.cpp
		DEPENDS wl3_catalog ${SYM} ${ROM}
		COMMENT "Generating the catalogue of the ROM's data")
endif()

# The development build also has an interpreter that runs the original code,
# which the traces compare the game against. -DWL3_INTERPRETER=OFF builds just
# the game.
option(WL3_INTERPRETER "Include the SM83 interpreter and the tests that use it" ON)
if(WL3_INTERPRETER)
	set(PORT_SOURCES ${GAME_SOURCES} src/cpu.c src/interp.c src/symtab.c src/trace.c ${DISASM_GEN_DIR}/sym_table.c)
else()
	set(PORT_SOURCES ${GAME_SOURCES})
endif()

add_executable(wl3
	src/apu.c
	src/gb.c
	src/input.c
	src/main.c
	src/mem.c
	src/png.c
	src/ppu.c
	src/savestate.c
	src/sha1.c
	src/assets/files.cpp
	src/assets/picture.cpp
	src/assets/store.cpp
	${DISASM_GEN_DIR}/asset_catalog.cpp
	${PORT_SOURCES}
	${DISASM_GEN_DIR}/syms.h
	${DISASM_GEN_DIR}/constants.h)
# The disassembly's headers first: an old build directory may still hold
# its own copies in generated/.
target_include_directories(wl3 PRIVATE src ${DISASM_GEN_DIR} ${GEN_DIR})
if(WL3_INTERPRETER)
	target_compile_definitions(wl3 PRIVATE WL3_INTERPRETER=1)
else()
	target_compile_definitions(wl3 PRIVATE WL3_INTERPRETER=0)
endif()
# SDL2main (Windows entry point) must come before SDL2 on the link line.
if(TARGET SDL2::SDL2main)
	target_link_libraries(wl3 PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(wl3 PRIVATE SDL2::SDL2)
if(WIN32)
	target_link_libraries(wl3 PRIVATE ws2_32) # the co-op's network
endif()
if(WL3_BUILD_ROM)
	add_dependencies(wl3 rom)
endif()
# On Windows, put the DLLs wl3.exe needs (SDL2.dll) next to it, so it runs
# from Explorer or a .bat file and not just from the MSYS2 shell. Runs on
# every build (copying only what changed), so an existing build gets them too.
if(WIN32 AND NOT CMAKE_VERSION VERSION_LESS 3.21)
	add_custom_target(wl3_dlls ALL
		# wl3.exe itself is listed too (copying it onto itself is a no-op) so
		# the command stays valid when there are no DLLs, e.g. static SDL2.
		COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:wl3> $<TARGET_FILE:wl3> $<TARGET_FILE_DIR:wl3>
		COMMAND_EXPAND_LISTS
		DEPENDS wl3)
endif()

if(MSVC)
	target_compile_options(wl3 PRIVATE /W3)
else()
	target_compile_options(wl3 PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

# Run from the build directory with the built (or given) ROM by default.
if(ROM)
	target_compile_definitions(wl3 PRIVATE WL3_DEFAULT_ROM="${ROM}")
endif()

enable_testing()
if(WL3_BUILD_ROM)
	# The committed copies of the generated headers must match the
	# disassembly (cmake --build build --target update_generated).
	foreach(f ${DISASM_GENERATED})
		add_test(NAME generated_${f} COMMAND ${CMAKE_COMMAND} -E compare_files --ignore-eol
			${GEN_DIR}/${f} ${COMMITTED_GEN_DIR}/${f})
		set_tests_properties(generated_${f} PROPERTIES LABELS quick)
	endforeach()
	# Every object update function the original has, the game has.
	add_executable(wl3_object_updates_test tools/object_updates_test.cpp)
	add_test(NAME object_updates COMMAND wl3_object_updates_test ${ROM} ${SYM} ${CMAKE_CURRENT_SOURCE_DIR}/src/native
		${REPO_ROOT}/src/data/object_params.asm ${REPO_ROOT}/src/data/object_data.asm)
	set_tests_properties(object_updates PROPERTIES LABELS quick)
endif()
# Two tests per recording in tests/inputs. They need the ROM and the
# interpreter.
if(ROM AND WL3_INTERPRETER)
	file(GLOB TEST_INPUTS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/inputs/*.input)
else()
	if(NOT ROM)
		message(STATUS "No ROM: set WL3_ROM to your Wario Land 3 ROM to run the tests")
	endif()
	set(TEST_INPUTS)
endif()
# The assets extracted from the ROM and loaded again are what it has. The
# assets_* tests below play from them.
if(ROM AND WL3_INTERPRETER)
	add_executable(wl3_assets_test tests/assets_test.cpp src/assets/files.cpp src/assets/picture.cpp src/assets/store.cpp
		${DISASM_GEN_DIR}/asset_catalog.cpp)
	target_include_directories(wl3_assets_test PRIVATE src)
	target_compile_definitions(wl3_assets_test PRIVATE WL3_INTERPRETER=1)
	set(TEST_ASSETS ${CMAKE_CURRENT_BINARY_DIR}/assets)
	add_test(NAME assets COMMAND wl3_assets_test ${ROM} ${TEST_ASSETS})
	set_tests_properties(assets PROPERTIES LABELS quick FIXTURES_SETUP assets)
endif()

foreach(input ${TEST_INPUTS})
	get_filename_component(name ${input} NAME_WE)
	# The whole game against the original, frame by frame.
	file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/traces)
	add_test(NAME trace_${name} COMMAND ${CMAKE_COMMAND} -DWL3=$<TARGET_FILE:wl3> -DINPUT=${input}
		-DTRACE=${CMAKE_CURRENT_BINARY_DIR}/traces/${name}.trace -P ${CMAKE_CURRENT_SOURCE_DIR}/tools/trace_test.cmake)
	# The quick tier (ctest -L quick, a few minutes): run before every commit.
	# The same without the original's code: only the game and its assets.
	add_test(NAME assets_${name} COMMAND ${CMAKE_COMMAND} -DWL3=$<TARGET_FILE:wl3> -DINPUT=${input} -DASSETS=${TEST_ASSETS}
		-DTRACE=${CMAKE_CURRENT_BINARY_DIR}/traces/${name}.trace -P ${CMAKE_CURRENT_SOURCE_DIR}/tools/trace_test.cmake)
	set_tests_properties(assets_${name} PROPERTIES DEPENDS trace_${name} FIXTURES_REQUIRED "assets;trace_${name}")
	set_tests_properties(trace_${name} PROPERTIES FIXTURES_SETUP trace_${name})
	set_tests_properties(trace_${name} assets_${name} PROPERTIES LABELS quick)
endforeach()

# Two games played together over this computer's own network, in step.
if(ROM AND WL3_INTERPRETER)
	add_executable(wl3_coop_test tests/coop_test.cpp src/savestate.c)
	target_include_directories(wl3_coop_test PRIVATE src ${DISASM_GEN_DIR} ${GEN_DIR})
	target_compile_definitions(wl3_coop_test PRIVATE WL3_INTERPRETER=1)
	add_dependencies(wl3_coop_test wl3) # which it runs, and whose build makes the headers
	find_package(Threads REQUIRED)
	target_link_libraries(wl3_coop_test PRIVATE Threads::Threads)
	set(COOP_TEST_DIR ${CMAKE_CURRENT_BINARY_DIR}/coop)
	file(MAKE_DIRECTORY ${COOP_TEST_DIR})
	add_test(NAME coop COMMAND wl3_coop_test $<TARGET_FILE:wl3> ${ROM} ${CMAKE_CURRENT_SOURCE_DIR}/tests/inputs ${COOP_TEST_DIR})
	set_tests_properties(coop PROPERTIES LABELS quick PROCESSORS 2)
endif()

# The game build, without the interpreter (what players run): the tests above
# all run the development build.
if(ROM AND WL3_INTERPRETER)
	add_test(NAME game_build COMMAND ${CMAKE_COMMAND} -DWL3=$<TARGET_FILE:wl3> -DROM=${ROM}
		-DSOURCE=${CMAKE_CURRENT_SOURCE_DIR} -DBUILD=${CMAKE_CURRENT_BINARY_DIR}/game -DGENERATOR=${CMAKE_GENERATOR}
		-DINPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/inputs/boot_through_n1.input
		-P ${CMAKE_CURRENT_SOURCE_DIR}/tools/game_build_test.cmake)
	set_tests_properties(game_build PROPERTIES LABELS quick PROCESSORS 4)
endif()
