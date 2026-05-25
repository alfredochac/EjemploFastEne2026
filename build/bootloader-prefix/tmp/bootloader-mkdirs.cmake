# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "C:/Espressif/frameworks/esp-idf-v5.3.1/components/bootloader/subproject"
  "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader"
  "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix"
  "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix/tmp"
  "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix/src/bootloader-stamp"
  "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix/src"
  "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix/src/bootloader-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix/src/bootloader-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "D:/Documentos/ITCh/Materias/Software_Embebido/Workspaces/SOf_EMB_ENE2025/WorkshopEne2026/build/bootloader-prefix/src/bootloader-stamp${cfgdir}") # cfgdir has leading slash
endif()
