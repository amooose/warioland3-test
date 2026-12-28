# One per-frame trace test: write the input's trace from the asm, then check
# the native routines against it (see src/trace.h).
#   cmake -DWL3=<wl3> -DINPUT=<x.input> -DTRACE=<x.trace> -P trace_test.cmake
# With -DASSETS=<folder>, check the game playing from the assets there against
# a trace already written. It must read nothing the ROM has otherwise.
set(from)
if(ASSETS)
	set(from --assets ${ASSETS})
else()
	execute_process(COMMAND ${WL3} --headless --input ${INPUT} --trace-write ${TRACE}
		RESULT_VARIABLE result OUTPUT_VARIABLE out ERROR_VARIABLE out)
	message("${out}")
	if(result)
		message(FATAL_ERROR "writing the trace failed")
	endif()
endif()
execute_process(COMMAND ${WL3} --headless ${from} --input ${INPUT} --trace-check ${TRACE}
	RESULT_VARIABLE result OUTPUT_VARIABLE out ERROR_VARIABLE out)
message("${out}")
if(result OR out MATCHES "isn't as in the ROM")
	message(FATAL_ERROR "the trace check failed")
endif()
