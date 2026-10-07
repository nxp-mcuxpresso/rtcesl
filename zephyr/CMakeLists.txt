# Copyright 2026 NXP
# SPDX-License-Identifier: Apache-2.0

if(NOT CONFIG_RTCESL)
  return()
endif()

# ---------------------------------------------------------------------------
# Select the correct RTCESL library sub-directory based on CPU core type.
# The github repo (nxp-mcuxpresso/rtcesl) mirrors the SDK middleware/rtcesl/
# layout: one folder per core variant, one sub-folder per toolchain.
# We always use the MCUX (ARM GCC-compatible) variant.
# ---------------------------------------------------------------------------

# GCC_M_CPU is set by Zephyr's ARM toolchain file, e.g. "cortex-m33+nodsp",
# "cortex-m33+fp", "cortex-m4", "cortex-m7", etc.
# Map it to the RTCESL folder name.

if(CONFIG_CPU_CORTEX_M33)
  if(CONFIG_FPU)
    set(RTCESL_CORE_DIR "CM33F_RTCESL_4.8.1_MCUX")
  else()
    set(RTCESL_CORE_DIR "CM33NODSP_RTCESL_4.8.1_MCUX")
  endif()
elseif(CONFIG_CPU_CORTEX_M4)
  if(CONFIG_FPU)
    set(RTCESL_CORE_DIR "CM4F_RTCESL_4.8.1_MCUX")
  else()
    message(FATAL_ERROR "RTCESL: CM4 without FPU is not supported.")
  endif()
elseif(CONFIG_CPU_CORTEX_M7)
  if(CONFIG_FPU)
    set(RTCESL_CORE_DIR "CM7F_RTCESL_4.8.1_MCUX")
  else()
    message(FATAL_ERROR "RTCESL: CM7 without FPU is not supported.")
  endif()
elseif(CONFIG_CPU_CORTEX_M85)
  set(RTCESL_CORE_DIR "CM85F_RTCESL_4.9.0_MCUX")
elseif(CONFIG_CPU_CORTEX_M23)
  set(RTCESL_CORE_DIR "CM23_RTCESL_4.9.1_MCUX")
elseif(CONFIG_CPU_CORTEX_M0 OR CONFIG_CPU_CORTEX_M0PLUS)
  set(RTCESL_CORE_DIR "CM0_RTCESL_4.9_MCUX")
else()
  message(FATAL_ERROR "RTCESL: Unsupported CPU core. "
    "Supported: CM0(P), CM23, CM33, CM4F, CM7F, CM85F.")
endif()

# Root of the RTCESL repo as checked out by west (parent of zephyr/)
get_filename_component(RTCESL_ROOT ${CMAKE_CURRENT_LIST_DIR}/.. ABSOLUTE)
set(RTCESL_LIB_ROOT "${RTCESL_ROOT}/${RTCESL_CORE_DIR}")

message(STATUS "RTCESL: using ${RTCESL_CORE_DIR}")

# ---------------------------------------------------------------------------
# Sub-library list present in each core variant directory
# ---------------------------------------------------------------------------
set(RTCESL_LIBS MLIB GFLIB GMCLIB GDFLIB AMCLIB PCLIB)

# Expose all include directories globally so any library/app can use them
foreach(lib ${RTCESL_LIBS})
  set(inc_dir "${RTCESL_LIB_ROOT}/${lib}/Include")
  if(EXISTS "${inc_dir}")
    zephyr_include_directories("${inc_dir}")
  else()
    message(WARNING "RTCESL: Include dir not found: ${inc_dir}")
  endif()
endforeach()

# ---------------------------------------------------------------------------
# Link pre-built static libraries.
# Collect all existing library paths first, then wrap them in
# --start-group/--end-group so cross-archive symbol references resolve.
# (e.g. AMCLIB and mcaa_lib both reference GFLIB symbols; without grouping
# the linker may not find them depending on archive scan order.)
# ---------------------------------------------------------------------------
set(RTCESL_LIB_FILES "")
foreach(lib ${RTCESL_LIBS})
  set(lib_file "${RTCESL_LIB_ROOT}/${lib}/lib${lib}.a")
  if(EXISTS "${lib_file}")
    list(APPEND RTCESL_LIB_FILES "${lib_file}")
  else()
    message(WARNING "RTCESL: Library not found (skipping): ${lib_file}")
  endif()
endforeach()

if(RTCESL_LIB_FILES)
  zephyr_link_libraries(-Wl,--start-group ${RTCESL_LIB_FILES} -Wl,--end-group)
endif()
