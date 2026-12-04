# SPDX-License-Identifier: MIT OR LicenseRef-CISST
# Copyright (c) 2011-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)
project (sawTextToSpeechAll VERSION 1.5.0)

find_package (cisst 1.5 REQUIRED)
cisst_cpack_settings (
  VENDOR "JHU"
  MAINTAINER "anton.deguet@jhu.edu")

add_subdirectory (components)

set (sawTextToSpeech_DIR "${sawTextToSpeechAll_BINARY_DIR}/components")
add_subdirectory (examples)

include (CPack)
cpack_add_component (sawTextToSpeech)
cpack_add_component (sawTextToSpeech-Examples
                     DEPENDS sawTextToSpeech)
