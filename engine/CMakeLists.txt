# The scalar graphs and optimized implementations share one set of controller definitions.
file(GLOB_RECURSE graphs CONFIGURE_DEPENDS algorithms/*.cpp optimized/*.cpp)
file(GLOB controllers CONFIGURE_DEPENDS controllers/*.cpp)
add_library(lexodrom STATIC bank/bank.cpp state_codec.cpp core.cpp sync.cpp engine.cpp analog/l224x_analog.c analog/vintage.c
  ${controllers} ${graphs})
target_include_directories(lexodrom PUBLIC include PRIVATE . controllers bank resampling analog)
target_compile_options(lexodrom PRIVATE -ffp-contract=off -fwrapv)
if(MINGW)
  target_compile_options(lexodrom PRIVATE -O2 -ffunction-sections -fdata-sections)
endif()
target_compile_options(lexodrom PRIVATE -Wall -Wextra -Wpedantic)
