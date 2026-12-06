  # The optional character exchange uses the original stage pause branch in
  # every graphics build. Keep this independent of native rendering selection.
  set(_wii_native_owned_pages)
  foreach(_chunk IN LISTS _wii_ppc_chunks)
    get_filename_component(_name "${_chunk}" NAME)
    if(_name STREQUAL "overlay_80089000_h85E6611173071FCD.c" OR
       _name STREQUAL "overlay_8002B000_h1E708778E2F3D782.c")
      list(APPEND _wii_native_owned_pages "${_name}")
      set(_mm9_gameplay_output "${CMAKE_BINARY_DIR}/native-gameplay-entries/${_name}")
      execute_process(COMMAND "${Python3_EXECUTABLE}" -B "${WIILLR_MM9_ROOT}/tools/native_renderer_entries.py"
        --source "${_chunk}" --output "${_mm9_gameplay_output}" --gameplay COMMAND_ERROR_IS_FATAL ANY)
      set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${_chunk}" "${WIILLR_MM9_ROOT}/tools/native_renderer_entries.py")
      list(REMOVE_ITEM _wii_ppc_chunks "${_chunk}")
      list(APPEND _wii_ppc_chunks "${_mm9_gameplay_output}")
    endif()
  endforeach()
  if(NOT WIILLR_MM9_RENDERER STREQUAL "none")
    set(_mm9_entry_count 0)
    set(_mm9_entry_names overlay_800D5000_hF28561AD0793EB68.c)
    set(_mm9_entry_args)
    if(WIILLR_MM9_FRAME STREQUAL "native")
      list(APPEND _mm9_entry_names overlay_80099000_hB4A449361DFA7467.c
        overlay_800A7000_hF8A0C39E65D5F103.c
        overlay_8009D000_hD295BDE95AA6CA50.c overlay_800E8000_hB0FDEF9B22C93FE2.c
        overlay_800EA000_hA12005351E132861.c
        overlay_8006D000_h02DCDA8CEA80E5E7.c
        overlay_8006E000_hCD847B23A2DF7BFA.c
        overlay_80083000_h748FAA87F633CA31.c overlay_80113000_hB4BBDB2F39E5B955.c)
      list(APPEND _mm9_entry_args --frame-owner)
    endif()
    list(LENGTH _mm9_entry_names _mm9_entry_expected)
    foreach(_chunk IN LISTS _wii_ppc_chunks)
      get_filename_component(_name "${_chunk}" NAME)
      if(_name IN_LIST _mm9_entry_names)
        list(APPEND _wii_native_owned_pages "${_name}")
        set(_mm9_entry_output "${CMAKE_BINARY_DIR}/native-render-entries/${_name}")
        execute_process(COMMAND "${Python3_EXECUTABLE}" -B "${WIILLR_MM9_ROOT}/tools/native_renderer_entries.py"
          --source "${_chunk}" --output "${_mm9_entry_output}" ${_mm9_entry_args} COMMAND_ERROR_IS_FATAL ANY)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
          "${_chunk}" "${WIILLR_MM9_ROOT}/tools/native_renderer_entries.py")
        list(REMOVE_ITEM _wii_ppc_chunks "${_chunk}")
        list(APPEND _wii_ppc_chunks "${_mm9_entry_output}")
        math(EXPR _mm9_entry_count "${_mm9_entry_count}+1")
      endif()
    endforeach()
    if(NOT _mm9_entry_count EQUAL _mm9_entry_expected)
      message(FATAL_ERROR "MM9 renderer requires its attested entry pages")
    endif()
  endif()
