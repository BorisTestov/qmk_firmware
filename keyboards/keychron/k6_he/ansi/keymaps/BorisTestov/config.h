#pragma once

#define RAW_USAGE_PAGE 0xB000
#define RAW_USAGE_ID   0x000B

//// Low power mode timeout overrides (for testing)
//#ifdef LK_WIRELESS_ENABLE
//#undef DEFAULT_PROCESS_TIME
//#define DEFAULT_PROCESS_TIME 5000  // 5 seconds when disconnected
//
//#undef CONNECTED_PROCESS_TIME
//#define CONNECTED_PROCESS_TIME 5000  // 5 seconds when connected (normally 30 min)
//
//// RGB backlight timeout overrides (must also timeout for sleep to work)
//#undef DISCONNECTED_BACKLIGHT_DISABLE_TIMEOUT
//#define DISCONNECTED_BACKLIGHT_DISABLE_TIMEOUT 5  // 5 seconds (normally 40)
//
//#undef CONNECTED_BACKLIGHT_DISABLE_TIMEOUT
//#define CONNECTED_BACKLIGHT_DISABLE_TIMEOUT 5  // 5 seconds (normally 600)
//#endif
