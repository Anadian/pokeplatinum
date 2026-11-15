#if !defined(CNO_DEBUG_H)
#define CNO_DEBUG_H 1


#if DEBUG_SLOTS_MINIGAME
#include "debug.h"
#define LOG(...) EmulatorLog( __VA_ARGS__ )
#define REC_LOG0() LOG("%s: received", __func__)
#define REC_LOG1(a) LOG("%s: received %u", __func__, a)
#define REC_LOG2(a, b) LOG("%s: received %u %u", __func__, a, b)
#define RET_LOG0(a) LOG("%s: returned", __func__)
#define RET_LOG1(a) LOG("%s: returned %u", __func__, a)
#else
#define LOG(...) 
#define REC_LOG0() 
#define REC_LOG1(a) 
#define REC_LOG2(a, b) 
#define RET_LOG0(a) 
#define RET_LOG1(a) 
#endif //defined(DEBUG_SLOTS_MINIGAME)

#endif //CNO_DEBUG_H
