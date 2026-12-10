#if !defined _SOFTGL_STATE
#define _SOFTGL_STATE

#include <stdint.h>

#include "./util/dynarr.h"

typedef struct SoftwareGL_Sprite sprite_t;
typedef struct SoftwareGL_Texture texture_t;

typedef struct SoftwareGL_RenderState {
    // Sprites - Pointers
    sprite_t* sprites;
    uint32_t* spriteIndices;
    uint32_t* spriteInvIndices;

    // Textures
    texture_t* textures;
    uint32_t* textureIndices;
    uint32_t* textureInvIndices;

    // Sprites - Variables
    uint32_t spriteCount;
    uint32_t spriteCapacity;
    uint32_t spriteIdCount, spriteInvIdCount;
    uint32_t spriteIdCapacity, spriteInvIdCapacity;

    // Textures - Variables
    uint32_t textureCount;
    uint32_t textureCapacity;
    uint32_t textureIdCount, textureInvIdCount;
    uint32_t textureIdCapacity, textureInvIdCapacity;

    // Internal screen resolution used by the software renderer
    // The three rendertargets all have this resolution
    uint32_t screenResolutionX;
    uint32_t screenResolutionY;

    // Texture IDs for each rendertarget
    uint32_t foregroundID;
    uint32_t playspaceID;
    uint32_t backgroundID;
} sglrstate_t;

sglrstate_t* InitializeSoftGL(uint32_t x, uint32_t y);
void DeleteSoftGL(sglrstate_t* state);

#endif
