#if !defined _SOFTGL_TEXTURE
#define _SOFTGL_TEXTURE

#include <stdint.h>

typedef struct SoftwareGL_RenderState sglrstate_t;

typedef struct SoftwareGL_Texture {
    uint8_t* data;

    uint32_t width;
    uint32_t height;
    uint32_t components;
} texture_t;

uint32_t CreateTexture(sglrstate_t* state, uint32_t width, uint32_t height, uint32_t components);
uint32_t CreateTextureFromPath(sglrstate_t* state, const char* path);
void DeleteTexture(sglrstate_t* state, uint32_t* textureID);

uint8_t* GetTextureData(sglrstate_t* state, uint32_t textureID);
texture_t GetTexture(sglrstate_t* state, uint32_t textureID);
size_t GetTextureSize(sglrstate_t* state, uint32_t textureID);

#endif
