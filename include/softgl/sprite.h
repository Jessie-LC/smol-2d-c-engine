#if !defined _SOFTGL_SPRITE
#define _SOFTGL_SPRITE

#include <stdint.h>

typedef struct SoftwareGL_RenderState sglrstate_t;

typedef struct SoftwareGL_Sprite {
    int32_t posX; // The horizontal position of the sprite
    int32_t posY; // The vertical position of the sprite
    int32_t width; // The width of the sprite in pixels
    int32_t height; // The height of the sprite in pixels

    uint32_t texture; // The ID of the texture used for rendering the sprite
    uint32_t layer; // The ID of the layer the sprite is to be rendered to
} sprite_t;

uint32_t CreateSprite(sglrstate_t* state, int32_t posX, int32_t posY, int32_t width, int32_t height, uint32_t texture, uint32_t layer);
void DeleteSprite(sglrstate_t* state, uint32_t* spriteID);

void UpdateSpritePosition(sglrstate_t* state, uint32_t spriteID, int32_t newPosX, int32_t newPosY);
void UpdateSpriteSize(sglrstate_t* state, uint32_t spriteID, int32_t newWidth, int32_t newHeight);
void DrawSprite(sglrstate_t* state, uint32_t spriteID);

#endif
