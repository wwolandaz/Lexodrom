add_library(vst_sdk STATIC
    base/source/baseiids.cpp
    base/source/fbuffer.cpp
    base/source/fdebug.cpp
    base/source/fdynlib.cpp
    base/source/fobject.cpp
    base/source/fstreamer.cpp
    base/source/fstring.cpp
    base/source/timer.cpp
    base/source/updatehandler.cpp
    base/thread/source/fcondition.cpp
    base/thread/source/flock.cpp
    pluginterfaces/base/conststringtable.cpp
    pluginterfaces/base/coreiids.cpp
    pluginterfaces/base/funknown.cpp
    pluginterfaces/base/ustring.cpp
    public.sdk/source/common/commoniids.cpp
    public.sdk/source/common/commonstringconvert.cpp
    public.sdk/source/common/openurl.cpp
    public.sdk/source/common/pluginview.cpp
    public.sdk/source/common/readfile.cpp
    public.sdk/source/common/systemclipboard_linux.cpp
    public.sdk/source/common/systemclipboard_win32.cpp
    public.sdk/source/common/threadchecker_linux.cpp
    public.sdk/source/common/threadchecker_win32.cpp
    public.sdk/source/main/moduleinit.cpp
    public.sdk/source/main/pluginfactory.cpp
    public.sdk/source/vst/utility/stringconvert.cpp
    public.sdk/source/vst/utility/systemtime.cpp
    public.sdk/source/vst/utility/testing.cpp
    public.sdk/source/vst/utility/vst2persistence.cpp
    public.sdk/source/vst/vstaudioeffect.cpp
    public.sdk/source/vst/vstbus.cpp
    public.sdk/source/vst/vstcomponent.cpp
    public.sdk/source/vst/vstcomponentbase.cpp
    public.sdk/source/vst/vsteditcontroller.cpp
    public.sdk/source/vst/vstinitiids.cpp
    public.sdk/source/vst/vstnoteexpressiontypes.cpp
    public.sdk/source/vst/vstparameters.cpp
    public.sdk/source/vst/vstpresetfile.cpp
    public.sdk/source/vst/vstrepresentation.cpp
)
if(APPLE)
  target_sources(vst_sdk PRIVATE
    public.sdk/source/common/systemclipboard_mac.mm
    public.sdk/source/common/threadchecker_mac.mm
    public.sdk/source/vst/utility/dataexchange.cpp
)
endif()
target_compile_definitions(vst_sdk PUBLIC RELEASE=1 PRIVATE SMTG_RENAME_ASSERT=1)
target_include_directories(vst_sdk PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(APPLE)
  set_source_files_properties(public.sdk/source/common/threadchecker_mac.mm PROPERTIES COMPILE_OPTIONS "-include;exception")
endif()
