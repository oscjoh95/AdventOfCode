#pragma once
#ifdef COMMON_EXPORTS
#define COMMON_EXPORT __declspec(dllexport)
#else
#define COMMON_EXPORT __declspec(dllimport)
#endif