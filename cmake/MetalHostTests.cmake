# Native Metal tests do not execute guest CPU code. Both macOS configurations use these targets.
if(APPLE)
	add_executable(macos_metal_tests EXCLUDE_FROM_ALL
		"${KYTY_TESTS_DIR}/macosMetalTests.cpp"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalContext.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalShaderTranslator.cpp"
		${gpu_tiler_shader_headers}
		"${fault_buffer_shader_header}"
		${gpu_blit_shader_headers}
		${fsr_shader_headers}
	)
	set_source_files_properties(
		"${KYTY_SOURCE_DIR}/graphics/metal/metalContext.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalRuntime.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalFormat.mm"
		PROPERTIES COMPILE_OPTIONS "-fobjc-arc;-fno-exceptions;-fno-rtti;-Wall"
	)
	target_link_libraries(macos_metal_tests
		fmt::fmt
		SDL3::SDL3-static
		spirv-cross-msl
		"-framework Metal"
		"-framework QuartzCore"
		"-framework Foundation"
	)
	target_include_directories(macos_metal_tests PRIVATE ${inc_headers})
	add_dependencies(macos_metal_tests fsr_shaders)
	if(BUILD_TESTING)
		add_test(NAME macos_metal COMMAND $<TARGET_FILE:macos_metal_tests>)
		set_tests_properties(macos_metal PROPERTIES TIMEOUT 90 LABELS "metal;gpu")
		add_test(NAME macos_metal_translation COMMAND $<TARGET_FILE:macos_metal_tests> --translate-only)
		set_tests_properties(macos_metal_translation PROPERTIES TIMEOUT 60 LABELS "metal;host-cpu")
		add_dependencies(kyty_tests macos_metal_tests)
	endif()

	add_executable(macos_metal_hito2_tests EXCLUDE_FROM_ALL
		"${KYTY_TESTS_DIR}/macosMetalHito2Tests.cpp"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalContext.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalRuntime.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalFormat.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalShaderTranslator.cpp"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalShaderAbi.cpp"
		${gpu_tiler_shader_headers}
		"${fault_buffer_shader_header}"
		${gpu_blit_shader_headers}
		${fsr_shader_headers}
	)
	set_source_files_properties(
		"${KYTY_SOURCE_DIR}/graphics/metal/metalContext.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalRuntime.mm"
		"${KYTY_SOURCE_DIR}/graphics/metal/metalFormat.mm"
		PROPERTIES COMPILE_OPTIONS "-fobjc-arc;-fno-exceptions;-fno-rtti;-Wall"
	)
	target_link_libraries(macos_metal_hito2_tests
		fmt::fmt
		Vulkan::Headers
		SDL3::SDL3-static
		spirv-cross-msl
		spirv-tools
		"-framework Metal"
		"-framework QuartzCore"
		"-framework Foundation"
	)
	target_include_directories(macos_metal_hito2_tests PRIVATE ${inc_headers})
	add_dependencies(macos_metal_hito2_tests fsr_shaders)
	if(BUILD_TESTING)
		add_test(NAME macos_metal_hito2 COMMAND $<TARGET_FILE:macos_metal_hito2_tests>)
		set_tests_properties(macos_metal_hito2 PROPERTIES TIMEOUT 90 LABELS "metal;gpu")
		add_dependencies(kyty_tests macos_metal_hito2_tests)
	endif()
endif()
