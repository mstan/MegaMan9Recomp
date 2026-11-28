# SPDX-License-Identifier: GPL-3.0-or-later
set(WIILLR_MM9_ROOT "${CMAKE_CURRENT_LIST_DIR}")
set(WIILLR_MENU_PROVIDER_ROOT "${WIILLR_MM9_ROOT}/external/WiiMenuProvider" CACHE PATH "Pinned Wii Menu runtime provider")
# Retain the original stock Menu layout in this product's optional boot route.
set(WIILLR_MENU_GRID_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/src/menu_grid.c")
if(NOT EXISTS "${WIILLR_MENU_PROVIDER_ROOT}/product.cmake")
  message(FATAL_ERROR "Initialize the pinned Wii Menu runtime provider")
endif()
include("${WIILLR_MENU_PROVIDER_ROOT}/product.cmake")
