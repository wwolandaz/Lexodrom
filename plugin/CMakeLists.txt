set(gpl "${PROJECT_SOURCE_DIR}/LICENSE")
set(identification "${CMAKE_CURRENT_SOURCE_DIR}/Identification.txt")
set(font "${PROJECT_SOURCE_DIR}/editor/Inter-OFL.txt")
set(steinberg "${PROJECT_SOURCE_DIR}/vendor/vst3/LICENSE.txt")
set(single "${SDK}/vst/vstsinglecomponenteffect.cpp")
set(output "${CMAKE_BINARY_DIR}/plugins")
if(APPLE)
  set_source_files_properties(vst.cpp PROPERTIES LANGUAGE OBJCXX)
  set(au "${PROJECT_SOURCE_DIR}/vendor/au")
  file(GLOB au_sources CONFIGURE_DEPENDS "${au}/src/AudioUnitSDK/*.cpp")
  add_library(au_sdk STATIC ${au_sources})
  target_include_directories(au_sdk PUBLIC "${au}/include")
  target_link_libraries(au_sdk PUBLIC "-framework AudioToolbox" "-framework CoreMIDI" "-framework CoreAudio" "-framework Accelerate")
  function(bundle target ext)
    add_library(${target} MODULE ${ARGN} ../editor/view.mm)
    target_link_libraries(${target} PRIVATE editor "-framework Cocoa" "-framework AudioToolbox")
    target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
    target_compile_definitions(${target} PRIVATE "${target}=1")
    set_target_properties(${target} PROPERTIES BUNDLE TRUE BUNDLE_EXTENSION ${ext} PREFIX ""
      OUTPUT_NAME Lexodrom MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/${target}.plist"
      LIBRARY_OUTPUT_DIRECTORY "${output}")
    set(resources "$<TARGET_BUNDLE_CONTENT_DIR:${target}>/Resources")
    set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS "${gpl}" "${identification}" "${font}" "${steinberg}" "${CMAKE_CURRENT_SOURCE_DIR}/${target}.plist")
    add_custom_command(TARGET ${target} POST_BUILD
      COMMAND "${CMAKE_COMMAND}" -E make_directory "${resources}"
      COMMAND "${CMAKE_COMMAND}" -E copy "${font}" "${resources}/Inter-OFL.txt"
      COMMAND "${CMAKE_COMMAND}" -E copy "${identification}" "${resources}/Identification.txt"
      COMMAND "${CMAKE_COMMAND}" -E copy "${gpl}" "${resources}/GPL-3.0.txt"
      COMMAND "${CMAKE_COMMAND}" -E copy "${au}/LICENSE.txt" "${resources}/AudioUnitSDK.txt"
      COMMAND "${CMAKE_COMMAND}" -E copy "${steinberg}" "${resources}/Steinberg.txt"
      COMMAND codesign --force --sign - --timestamp=none "$<TARGET_BUNDLE_DIR:${target}>" VERBATIM)
  endfunction()
  bundle(LEX_AU component au.mm)
  target_link_libraries(LEX_AU PRIVATE au_sdk)
  target_link_options(LEX_AU PRIVATE "LINKER:-exported_symbol,_LexodromFactory")
  bundle(LEX_VST vst3 vst.cpp "${SDK}/main/macmain.cpp" "${single}")
  target_link_options(LEX_VST PRIVATE "LINKER:-exported_symbol,_GetPluginFactory" "LINKER:-exported_symbol,_bundleEntry" "LINKER:-exported_symbol,_bundleExit")
else()
  add_library(LEX_VST MODULE vst.cpp "${SDK}/main/dllmain.cpp" "${single}")
  target_link_libraries(LEX_VST PRIVATE editor)
  set(contents "${output}/Lexodrom.vst3/Contents")
  set_target_properties(LEX_VST PROPERTIES PREFIX "" OUTPUT_NAME Lexodrom SUFFIX .vst3 LIBRARY_OUTPUT_DIRECTORY "${contents}/x86_64-win")
  set_property(TARGET LEX_VST APPEND PROPERTY LINK_DEPENDS "${gpl}" "${identification}" "${font}" "${steinberg}")
  add_custom_command(TARGET LEX_VST POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${contents}/Resources"
    COMMAND "${CMAKE_COMMAND}" -E copy "${font}" "${contents}/Resources/Inter-OFL.txt"
    COMMAND "${CMAKE_COMMAND}" -E copy "${identification}" "${contents}/Resources/Identification.txt"
    COMMAND "${CMAKE_COMMAND}" -E copy "${gpl}" "${contents}/Resources/GPL-3.0.txt"
    COMMAND "${CMAKE_COMMAND}" -E copy "${steinberg}" "${contents}/Resources/Steinberg.txt" VERBATIM)
endif()
target_link_libraries(LEX_VST PRIVATE vst_sdk)
target_compile_definitions(LEX_VST PRIVATE LEXODROM_VERSION="${PROJECT_VERSION}")
