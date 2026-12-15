#if !defined _SOFTGL_CONSTANTS
#define _SOFTGL_CONSTANTS

#include <stdint.h>

static constexpr int32_t SOFTGL_TEXTURE_ALLOC_FAILURE = -4;
static constexpr int32_t  SOFTGL_SPRITE_ALLOC_FAILURE = -3;
static constexpr int32_t   SOFTGL_STATE_ALLOC_FAILURE = -2;
static constexpr int32_t     SOFTGL_AMBIGUOUS_FAILURE = -1;
static constexpr int32_t          SOFTGL_INIT_SUCCESS = 0;

static constexpr uint32_t SOFTGL_NULL_TEXTURE_ID = 0xFFFFFFFFu;
static constexpr uint32_t  SOFTGL_NULL_SPRITE_ID = 0xFFFFFFFFu;

static constexpr uint32_t  SOFTGL_INITIAL_SPRITE_CAPACITY = 256u;
static constexpr uint32_t SOFTGL_INITIAL_TEXTURE_CAPACITY = 32u;

static constexpr uint32_t  SOFTGL_MAXIMUM_SPRITE_CAPACITY = 4096u;
static constexpr uint32_t SOFTGL_MAXIMUM_TEXTURE_CAPACITY = 512u;

#endif
