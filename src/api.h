#pragma once

#if defined _WIN32 || defined __CYGWIN__
#  define MCConnectModules_DLLIMPORT __declspec(dllimport)
#  define MCConnectModules_DLLEXPORT __declspec(dllexport)
#  define MCConnectModules_DLLLOCAL
#else
// On Linux, for GCC >= 4, tag symbols using GCC extension.
#  if __GNUC__ >= 4
#    define MCConnectModules_DLLIMPORT __attribute__((visibility("default")))
#    define MCConnectModules_DLLEXPORT __attribute__((visibility("default")))
#    define MCConnectModules_DLLLOCAL __attribute__((visibility("hidden")))
#  else
// Otherwise (GCC < 4 or another compiler is used), export everything.
#    define MCConnectModules_DLLIMPORT
#    define MCConnectModules_DLLEXPORT
#    define MCConnectModules_DLLLOCAL
#  endif // __GNUC__ >= 4
#endif // defined _WIN32 || defined __CYGWIN__

#ifdef MCConnectModules_STATIC
// If one is using the library statically, get rid of
// extra information.
#  define MCConnectModules_DLLAPI
#  define MCConnectModules_LOCAL
#else
// Depending on whether one is building or using the
// library define DLLAPI to import or export.
#  ifdef MCConnectModules_EXPORTS
#    define MCConnectModules_DLLAPI MCConnectModules_DLLEXPORT
#  else
#    define MCConnectModules_DLLAPI MCConnectModules_DLLIMPORT
#  endif // MCConnectModules_EXPORTS
#  define MCConnectModules_LOCAL MCConnectModules_DLLLOCAL
#endif // MCConnectModules_STATIC