# SPDX-License-Identifier: MIT OR LicenseRef-CISST
# Copyright (c) 2009-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)
project (sawTextToSpeechExample VERSION 1.5.0)

find_package (cisst 1.5 REQUIRED COMPONENTS
  cisstCommon
  cisstVector
  cisstOSAbstraction
  cisstMultiTask
  cisstParameterTypes)
find_package (sawTextToSpeech 1.4.1 REQUIRED)
include_directories (${sawTextToSpeech_INCLUDE_DIR})
link_directories (${sawTextToSpeech_LIBRARY_DIR})

add_executable (sawTextToSpeechExample main.cpp)
set_target_properties (sawTextToSpeechExample PROPERTIES FOLDER "sawTextToSpeech")
target_link_libraries (sawTextToSpeechExample PRIVATE
  ${sawTextToSpeech_LIBRARIES}
  ${cisst_LIBRARIES})

install (TARGETS sawTextToSpeechExample COMPONENT sawTextToSpeech-Examples
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib)
