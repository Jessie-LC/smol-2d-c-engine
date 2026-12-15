#include <stdint.h>
#include <string.h>
#include <malloc.h>

#include "./softgl/constants.h"
#include "./softgl/sprite.h"
#include "./softgl/texture.h"
#include "./softgl/state.h"

static void PushBackS(sglrstate_t* state, sprite_t sprite) {
    // Check if we need to resize the vector
    if (state->spriteCount == state->spriteCapacity) {
        // Resize vector
        state->spriteCapacity = 2*state->spriteCapacity;
        state->sprites        = (sprite_t*)realloc(&state->sprites[0], sizeof(sprite_t)*state->spriteCapacity);
    }
    // Push value onto vector
    state->sprites[state->spriteCount] = sprite;
    state->spriteCount++;
}
static void PushBackSID(sglrstate_t* state, uint32_t index) {
    // Check if we need to resize the vector
    if (state->spriteIdCount == state->spriteIdCapacity) {
        // Resize vector
        state->spriteIdCapacity = 2*state->spriteIdCapacity;
        state->spriteIndices    = (uint32_t*)realloc(&state->spriteIndices[0], sizeof(uint32_t)*state->spriteIdCapacity);
    }
    // Push value onto vector
    state->spriteIndices[state->spriteIdCount] = index;
    state->spriteIdCount++;
}
static void PushBackSINVID(sglrstate_t* state, uint32_t index) {
    // Check if we need to resize the vector
    if (state->spriteInvIdCount == state->spriteInvIdCapacity) {
        // Resize vector
        state->spriteInvIdCapacity = 2*state->spriteInvIdCapacity;
        state->spriteInvIndices    = (uint32_t*)realloc(&state->spriteInvIndices[0], sizeof(uint32_t)*state->spriteInvIdCapacity);
    }
    // Push value onto vector
    state->spriteInvIndices[state->spriteInvIdCount] = index;
    state->spriteInvIdCount++;
}

uint32_t CreateSprite(sglrstate_t* state, int32_t posX, int32_t posY, int32_t width, int32_t height, uint32_t texture, uint32_t layer) {
    // Create sprite to be pushed onto vector
    sprite_t sprite;
    sprite.posX    = posX;
    sprite.posY    = posY;
    sprite.width   = width;
    sprite.height  = height;
    sprite.texture = texture;
    sprite.layer   = layer;

    if (state->spriteCount >= SOFTGL_MAXIMUM_SPRITE_CAPACITY) {
        return SOFTGL_NULL_SPRITE_ID;
    }

    uint32_t id = 0u;
    // Check if there are more InvIndices available than sprites
    if (state->spriteInvIdCount > state->spriteCount) {
        // If there is use an existing index stored in InvIndices and push the sprite
        id = state->spriteInvIndices[state->spriteCount];
        state->spriteIndices[id] = state->spriteCount;
        PushBackS(state, sprite);
        return id;
    }
    // Otherwise create a new index and InvIndex and push the sprite
    id = state->spriteCount;
    PushBackSID(state, id);
    PushBackSINVID(state, id);
    state->spriteIndices[id] = state->spriteCount;
    PushBackS(state, sprite);
    return id;
}
void DeleteSprite(sglrstate_t* state, uint32_t* spriteID) {
    uint32_t id = *spriteID;

    // Check if the ID is even valid
    if (id >= state->spriteCount) {
        return;
    }
    if (state->spriteIndices[id] >= state->spriteCount) {
        return;
    }

    // Get the data ID, the last data ID, and the last ID
    // These are needed to swap the data, sprite/invindex, with the last data in the vector
    // Last ID is used, alongside ID, to swap the index with the last index in the vector
    uint32_t     dataID = state->spriteIndices[id];
    uint32_t lastDataID = state->spriteCount-1u;
    uint32_t     lastID = state->spriteInvIndices[lastDataID];

    // Swap the sprite at dataID with the sprite at lastDataID
    sprite_t tmpS = state->sprites[dataID];
    state->sprites[dataID]     = state->sprites[lastDataID];
    state->sprites[lastDataID] = tmpS;

    // Swap the inv index at dataID with the inv index at lastDataID
    uint32_t tmpI = state->spriteInvIndices[dataID];
    state->spriteInvIndices[dataID]     = state->spriteInvIndices[lastDataID];
    state->spriteInvIndices[lastDataID] = tmpI;

    // Swap the index at id with the index at lastID
    uint32_t tmp = state->spriteIndices[id];
    state->spriteIndices[id]     = state->spriteIndices[lastID];
    state->spriteIndices[lastID] = tmp;

    // Set the sprite ID to NULL
    *spriteID = SOFTGL_NULL_SPRITE_ID;

    // Decrement the sprite so the deleted sprite is inaccessible
    state->spriteCount--;
}

void UpdateSpritePosition(sglrstate_t* state, uint32_t spriteID, int32_t newPosX, int32_t newPosY) {
    if (spriteID >= state->spriteCount) {
        return;
    }
    if (state->spriteIndices[spriteID] >= state->spriteCount) {
        return;
    }

    uint32_t id = state->spriteIndices[spriteID];
    state->sprites[id].posX = newPosX;
    state->sprites[id].posY = newPosY;
}
void UpdateSpriteSize(sglrstate_t* state, uint32_t spriteID, int32_t newWidth, int32_t newHeight) {
    if (spriteID >= state->spriteCount) {
        return;
    }
    if (state->spriteIndices[spriteID] >= state->spriteCount) {
        return;
    }

    uint32_t id = state->spriteIndices[spriteID];
    state->sprites[id].width  = newWidth;
    state->sprites[id].height = newHeight;
}
void DrawSprite(sglrstate_t* state, uint32_t spriteID) {
    if (spriteID >= state->spriteCount) {
        return;
    }
    if (state->spriteIndices[spriteID] >= state->spriteCount) {
        return;
    }

    uint32_t           id = state->spriteIndices[spriteID];
    sprite_t       sprite = state->sprites[id];
    texture_t     texture = GetTexture(state, sprite.texture);
    texture_t destTexture = GetTexture(state, sprite.layer);
    uint8_t*  textureData = GetTextureData(state, sprite.texture);
    uint8_t*  destination = GetTextureData(state, sprite.layer);

    int32_t startX = sprite.posX - sprite.width/2u;
    int32_t startY = sprite.posY - sprite.height/2u;
    int32_t   endX = sprite.posX + sprite.width/2u;
    int32_t   endY = sprite.posY + sprite.height/2u;
    for(int32_t y = startY; y < endY; ++y) {
        if (y >= destTexture.height) {
            continue;
        }
        if (y < 0) {
            continue;
        }

        for(int32_t x = startX; x < endX; ++x) {
            if (x >= destTexture.width) {
                continue;
            }
            if (x < 0) {
                continue;
            }

            int coord[2] = {
                (x-sprite.posX)+sprite.width/2u, 
                (y-sprite.posY)+sprite.height/2u 
            };
            coord[0] = (int32_t)(((float)coord[0] / (float)sprite.width) * (float)texture.width);
            coord[1] = (int32_t)(((float)coord[1] / (float)sprite.height) * (float)texture.height);

            uint32_t textureIndex = 4u * (coord[0] + coord[1] * texture.width);
            if (textureData[textureIndex + 3u] < 1u) {
                continue;
            }
            uint32_t destinationIndex = 4u * (x + y * destTexture.width);
            memcpy(destination + destinationIndex, textureData + textureIndex, 4u);
        }
    }
}
