#include <stdint.h>
#include <string.h>
#include <malloc.h>

#include "stb_image.h"

#include "./softgl/constants.h"
#include "./softgl/texture.h"
#include "./softgl/state.h"

static void PushBackT(sglrstate_t* state, texture_t texture) {
    // Check if we need to resize the vector
    if (state->textureCount == state->textureCapacity) {
        // Resize vector
        state->textureCapacity = 2*state->textureCapacity;
        state->textures        = (texture_t*)realloc(&state->textures[0], sizeof(texture_t)*state->textureCapacity);
    }
    // Push value onto vector
    state->textures[state->textureCount] = texture;
    state->textureCount++;
}
static void PushBackTID(sglrstate_t* state, uint32_t index) {
    // Check if we need to resize the vector
    if (state->textureIdCount == state->textureIdCapacity) {
        // Resize vector
        state->textureIdCapacity = 2*state->textureIdCapacity;
        state->textureIndices    = (uint32_t*)realloc(&state->textureIndices[0], sizeof(uint32_t)*state->textureIdCapacity);
    }
    // Push value onto vector
    state->textureIndices[state->textureIdCount] = index;
    state->textureIdCount++;
}
static void PushBackTINVID(sglrstate_t* state, uint32_t index) {
    // Check if we need to resize the vector
    if (state->textureInvIdCount == state->textureInvIdCapacity) {
        // Resize vector
        state->textureInvIdCapacity = 2*state->textureInvIdCapacity;
        state->textureInvIndices    = (uint32_t*)realloc(&state->textureInvIndices[0], sizeof(uint32_t)*state->textureInvIdCapacity);
    }
    // Push value onto vector
    state->textureInvIndices[state->textureInvIdCount] = index;
    state->textureInvIdCount++;
}

uint32_t CreateTexture(sglrstate_t* state, uint32_t width, uint32_t height, uint32_t components) {
    // Create texture to be pushed onto the vector
    texture_t texture;
    texture.data       = (uint8_t*)malloc(sizeof(uint8_t)*width*height*components);
    texture.width      = width;
    texture.height     = height;
    texture.components = components;
    memset(&texture.data[0], 0u, sizeof(uint8_t)*width*height*components);

    uint32_t id = 0u;
    // Check if there are more InvIndices available than there are textures
    if (state->textureInvIdCount > state->textureCount) {
        // If there is use an existing index stored in the InvIndices vector and push the texture
        id = state->textureInvIndices[state->textureCount];
        state->textureIndices[id] = state->textureCount;
        PushBackT(state, texture);
        return id;
    }
    // Otherwise create a new index and inv index and push the texture
    id = state->textureCount;
    PushBackTID(state, id);
    PushBackTINVID(state, id);
    state->textureIndices[id] = state->textureCount;
    PushBackT(state, texture);
    return id;
}
uint32_t CreateTextureFromPath(sglrstate_t* state, const char* path) {
    // Load texture to be pushed onto the vector
    texture_t texture;
    uint32_t width;
    uint32_t height;
    uint32_t components;
    texture.data       = stbi_load(path, &width, &height, &components, 4);
    texture.width      = width;
    texture.height     = height;
    texture.components = components;

    if (state->textureCount >= SOFTGL_MAXIMUM_TEXTURE_CAPACITY) {
        return SOFTGL_NULL_TEXTURE_ID;
    }

    uint32_t id = 0u;
    // Check if there are more InvIndices available than there are textures
    if (state->textureInvIdCount > state->textureCount) {
        // If there is use an existing index stored in the InvIndices vector and push the texture
        id = state->textureInvIndices[state->textureCount];
        state->textureIndices[id] = state->textureCount;
        PushBackT(state, texture);
        return id;
    }
    // Otherwise create a new index and inv index and push the texture
    id = state->textureCount;
    PushBackTID(state, id);
    PushBackTINVID(state, id);
    state->textureIndices[id] = state->textureCount;
    PushBackT(state, texture);
    return id;
}
void DeleteTexture(sglrstate_t* state, uint32_t* textureID) {
    uint32_t id = *textureID;

    // Check if the ID is even valid
    if (id >= state->textureCount) {
        return;
    }
    if (state->textureIndices[id] >= state->textureCount) {
        return;
    }

    // Get the data ID, the last data ID, and the last ID
    // These are needed to swap the data, texture/invindex, with the last data in the vector
    // Last ID is used, alongside ID, to swap the index with the last index in the vector
    uint32_t     dataID = state->textureIndices[id];
    uint32_t lastDataID = state->textureCount-1u;
    uint32_t     lastID = state->textureInvIndices[lastDataID];

    // Swap the texture at dataID with the texture at lastDataID
    texture_t tmpT = state->textures[dataID];
    state->textures[dataID]     = state->textures[lastDataID];
    state->textures[lastDataID] = tmpT;

    // Swap the inv index at dataID with the inv index at lastDataID
    uint32_t tmpI = state->textureInvIndices[dataID];
    state->textureInvIndices[dataID]     = state->textureInvIndices[lastDataID];
    state->textureInvIndices[lastDataID] = tmpI;

    // Swap the index at id with the index at lastID
    uint32_t tmp = state->textureIndices[id];
    state->textureIndices[id]     = state->textureIndices[lastID];
    state->textureIndices[lastID] = tmp;

    // Free the texture memory
    free(state->textures[dataID].data);
    state->textures[dataID].data = NULL;

    // Set the texture ID to NULL
    *textureID = SOFTGL_NULL_TEXTURE_ID;

    // Decrement the texture count so the deleted texture is inaccessible
    state->textureCount--;
}

uint8_t* GetTextureData(sglrstate_t* state, uint32_t textureID) {
    uint32_t id = state->textureIndices[textureID];
    return state->textures[id].data;
}
texture_t GetTexture(sglrstate_t* state, uint32_t textureID) {
    uint32_t id = state->textureIndices[textureID];
    return state->textures[id];
}
size_t GetTextureSize(sglrstate_t* state, uint32_t textureID) {
    texture_t texture = GetTexture(state, textureID);
    return texture.width*texture.height*texture.components;
}

