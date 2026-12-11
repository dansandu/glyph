#pragma once
#if defined(_WIN32)
#if defined(DANSANDU_GLYPH_BUILDING)
#define DANSANDU_GLYPH_EXPORT __declspec(dllexport)
#else
#define DANSANDU_GLYPH_EXPORT __declspec(dllimport)
#endif
#else
#define DANSANDU_GLYPH_EXPORT __attribute__((visibility("default")))
#endif
