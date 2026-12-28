//==================================================================
// SPDX-License-Identifier: ISC
// Copyright 2026 Lee Louque.
//==================================================================
#pragma once

#ifndef _ROY_DEFS_H_
#define _ROY_DEFS_H_
//==================================================================
#ifdef _WIN32
  #define PLATFORM_TYPE_WINDOWS 1

  #if defined(_M_X64) || defined(_M_IA64)
    #define PLATFORM_BITDEPTH_64 1
  #else
    #define PLATFORM_BITDEPTH_32 1
  #endif

#elif defined (LINUX) || defined (__linux__)
  #define PLATFORM_TYPE_LINUX  1

  #if defined (__LP64__) || defined (_LP64)
    #define PLATFORM_BITDEPTH_64 1
  #else
    #define PLATFORM_BITDEPTH_32 1
  #endif

#elif __APPLE__
  #define PLATFORM_TYPE_MAC 1

  #if defined (__LP64__) || defined (_LP64)
    #define PLATFORM_BITDEPTH_64 1
  #else
    #define PLATFORM_BITDEPTH_32 1
  #endif

#else
  #pragma error unknown platform
#endif

#define roy_namespace_use using namespace roy;
#define roy_namespace_start namespace roy {
#define roy_namespace_end }
//==================================================================
#endif // _ROY_DEFS_H_
