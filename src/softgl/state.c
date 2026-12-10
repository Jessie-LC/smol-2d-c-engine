#include <stdint.h>
#include <malloc.h>

#include "./softgl/constants.h"
#include "./softgl/state.h"
#include "./softgl/texture.h"
#include "./softgl/sprite.h"

sglrstate_t* InitializeSoftGL(uint32_t x, uint32_t y) {
    sglrstate_t* state = (sglrstate_t*)malloc(sizeof(sglrstate_t));
    if (!state) {
        return NULL;
    }

    // Initialize the sprite pointers
    state->sprites          = (sprite_t*)malloc(sizeof(sprite_t)*SOFTGL_INITIAL_SPRITE_CAPACITY);
    if (!state->sprites) {
        return NULL;
    }
    state->spriteIndices    = (uint32_t*)malloc(sizeof(uint32_t)*SOFTGL_INITIAL_SPRITE_CAPACITY);
    if (!state->spriteIndices) {
        return NULL;
    }
    state->spriteInvIndices = (uint32_t*)malloc(sizeof(uint32_t)*SOFTGL_INITIAL_SPRITE_CAPACITY);
    if (!state->spriteInvIndices) {
        return NULL;
    }

    // Initialize the texture pointers
    state->textures          = (texture_t*)malloc(sizeof(texture_t)*SOFTGL_INITIAL_TEXTURE_CAPACITY);
    if (!state->textures) {
        return NULL;
    }
    state->textureIndices    =  (uint32_t*)malloc( sizeof(uint32_t)*SOFTGL_INITIAL_TEXTURE_CAPACITY);
    if (!state->textureIndices) {
        return NULL;
    }
    state->textureInvIndices =  (uint32_t*)malloc( sizeof(uint32_t)*SOFTGL_INITIAL_TEXTURE_CAPACITY);
    if (!state->textureInvIndices) {
        return NULL;
    }

    // Initialize sprite variables
    state->spriteCount      = 0u;
    state->spriteIdCount    = 0u;
    state->spriteInvIdCount = 0u;

    state->spriteCapacity      = SOFTGL_INITIAL_SPRITE_CAPACITY;
    state->spriteIdCapacity    = SOFTGL_INITIAL_SPRITE_CAPACITY;
    state->spriteInvIdCapacity = SOFTGL_INITIAL_SPRITE_CAPACITY;

    // Initialize texture variables
    state->textureCount      = 0u;
    state->textureIdCount    = 0u;
    state->textureInvIdCount = 0u;

    state->textureCapacity      = SOFTGL_INITIAL_TEXTURE_CAPACITY;
    state->textureIdCapacity    = SOFTGL_INITIAL_TEXTURE_CAPACITY;
    state->textureInvIdCapacity = SOFTGL_INITIAL_TEXTURE_CAPACITY;

    state->foregroundID = CreateTexture(state, x, y, 4);
    state->playspaceID  = CreateTexture(state, x, y, 4);
    state->backgroundID = CreateTexture(state, x, y, 4);

    return state;
}

static void FreeSprites(sglrstate_t* state) {
    // Free the vectors
    free(state->sprites);
    free(state->spriteIndices);
    free(state->spriteInvIndices);
}
static void FreeTextures(sglrstate_t* state) {
    for(uint32_t i = 0u; i < state->textureCount; ++i) {
        // Loop over every texture and if it contains non-NULL data free the data
        if (state->textures[i].data) {
            free(state->textures[i].data);
        }
    }
    // Free the vectors
    free(state->textures);
    free(state->textureIndices);
    free(state->textureInvIndices);
}
void DeleteSoftGL(sglrstate_t* state) {
    // Free all the memory used by the software GL
    FreeSprites(state);
    FreeTextures(state);
    free(state);
}
