# MUSA build support for the CUDA-compatible DGL GPU source set.

if(NOT USE_MUSA)
  return()
endif()

if(NOT MUSA_CCCL_PATH)
  message(FATAL_ERROR
    "MUSA_CCCL_PATH must name the extracted CCCL develop-2.8.5 checkout")
endif()

foreach(_cccl_dir thrust cub)
  if(NOT IS_DIRECTORY "${MUSA_CCCL_PATH}/${_cccl_dir}")
    message(FATAL_ERROR
      "MUSA_CCCL_PATH is missing ${_cccl_dir}: ${MUSA_CCCL_PATH}")
  endif()
endforeach()

set(_musa_cccl_include_dirs
  "${MUSA_CCCL_PATH}/thrust"
  "${MUSA_CCCL_PATH}/cub")
if(IS_DIRECTORY "${MUSA_CCCL_PATH}/libcudacxx/include")
  list(APPEND _musa_cccl_include_dirs
    "${MUSA_CCCL_PATH}/libcudacxx/include")
endif()
if(IS_DIRECTORY "${MUSA_CCCL_PATH}/libmusacxx/include")
  list(APPEND _musa_cccl_include_dirs
    "${MUSA_CCCL_PATH}/libmusacxx/include")
endif()

list(PREPEND CMAKE_MODULE_PATH "/usr/local/musa/cmake")
if(NOT CMAKE_MUSA_COMPILER)
  find_program(CMAKE_MUSA_COMPILER mcc
    HINTS "${MUSAToolkit_ROOT}/bin" "/usr/local/musa/bin"
    REQUIRED)
endif()
include(EnableMUSALanguage)
find_package(MUSAToolkit 5.2 REQUIRED)
enable_language(MUSA)

if(NOT MUSA_ARCH MATCHES "^mp_[0-9]+$")
  message(FATAL_ERROR "Invalid MUSA_ARCH '${MUSA_ARCH}' (expected mp_NN)")
endif()

macro(dgl_config_musa linker_libs musa_sources)
  add_definitions(-DDGL_USE_CUDA -DDGL_USE_MUSA -DCCCL_USING_MUSA)
  # Keep the registered CCCL checkout ahead of the toolkit's bundled CUB and
  # Thrust.  Combining both sets in one SYSTEM call lets imported MUSA targets
  # place MUSAToolkit_INCLUDE_DIRS first and silently shadows the artifact.
  include_directories(BEFORE ${_musa_cccl_include_dirs})
  include_directories(SYSTEM "${MUSAToolkit_INCLUDE_DIRS}")

  # DGL keeps the upstream .cu suffix.  Explicitly select MUSA because the
  # MUSA CMake language otherwise recognizes only .mu files.
  set_source_files_properties(${musa_sources} PROPERTIES LANGUAGE MUSA)
  string(APPEND CMAKE_MUSA_FLAGS
    " -x musa --offload-arch=${MUSA_ARCH} -std=c++17 -Wno-deprecated-declarations")
  if(USE_OPENMP)
    string(APPEND CMAKE_MUSA_FLAGS " -Xcompiler=-fopenmp")
  endif()

  list(APPEND ${linker_libs}
    MUSA::musart
    MUSA::mublas
    MUSA::musparse
    MUSA::murand)

  message(STATUS "MUSAToolkit_VERSION: ${MUSAToolkit_VERSION}")
  message(STATUS "MUSA compiler: ${CMAKE_MUSA_COMPILER}")
  message(STATUS "MUSA architecture: ${MUSA_ARCH}")
  message(STATUS "MUSA CCCL: ${MUSA_CCCL_PATH}")
  message(STATUS "CMAKE_MUSA_FLAGS: ${CMAKE_MUSA_FLAGS}")
endmacro()
