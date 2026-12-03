# SPDX-License-Identifier: GPL-3.0-or-later
set(WIILLR_MM9_ROOT "${CMAKE_CURRENT_LIST_DIR}")
set(WIILLR_MENU_PROVIDER_ROOT "${WIILLR_MM9_ROOT}/external/WiiMenuProvider" CACHE PATH "Pinned Wii Menu runtime provider")
# The optional Menu route uses the real grid supplied by the Menu provider.
if(NOT EXISTS "${WIILLR_MENU_PROVIDER_ROOT}/product.cmake")
  message(FATAL_ERROR "Initialize the pinned Wii Menu runtime provider")
endif()
include("${WIILLR_MENU_PROVIDER_ROOT}/product.cmake")
