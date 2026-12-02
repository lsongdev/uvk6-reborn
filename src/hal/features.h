#ifndef HAL_FEATURES_H
#define HAL_FEATURES_H
// Isolated tests retain legacy flags. Firmware board config overrides them.
#ifndef UVK6_ENABLE_SI4732
#define UVK6_ENABLE_SI4732 0
#endif
#ifndef UVK6_ENABLE_BK1080
#define UVK6_ENABLE_BK1080 (!UVK6_ENABLE_SI4732)
#endif
#ifndef BOARD_HAS_SI4732
#define BOARD_HAS_SI4732 UVK6_ENABLE_SI4732
#endif
#ifndef BOARD_HAS_BK1080
#define BOARD_HAS_BK1080 UVK6_ENABLE_BK1080
#endif
#if (BOARD_HAS_SI4732 != 0 && BOARD_HAS_SI4732 != 1) || \
    (BOARD_HAS_BK1080 != 0 && BOARD_HAS_BK1080 != 1)
#error "Receiver capability flags must be 0 or 1"
#endif
#endif
