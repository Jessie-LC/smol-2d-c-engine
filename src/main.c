#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#include "./opengl/window.h"
#include "./opengl/shader.h"
#include "./opengl/texture.h"
#include "./opengl/framebuffer.h"

#include "./softgl/state.h"
#include "./softgl/sprite.h"
#include "./softgl/texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

typedef struct Transform {
    float positionX;
    float positionY;

    float velocityX;
    float velocityY;

    float accelerationX;
    float accelerationY;
} transform_t;

typedef struct Statistics {
    int32_t health;
    int32_t stamina;

    int32_t maxHealth;
    int32_t maxStamina;
} statistics_t;

typedef struct Entity {
    uint32_t  transformID; // Transform ID, used by everything
    uint32_t      statsID; // Statistics ID, used by NPCs, enemies, and players
    uint32_t      stateID; // AI State Machine ID, not used by player
    uint32_t controllerID; // Player Controller ID, not used by non-player entities

    uint32_t spriteID; // Sprite ID, used by anything that needs rendered
} entity_t;

typedef struct EntitySystem {
} entitysystem_t;

typedef struct GameState {
} gamestate_t;

int main(int argc, char** argv) {
    stbi_set_flip_vertically_on_load(true);

    int32_t   resX = 1280;
    int32_t   resY = 720;
    int32_t   posX = 512;
    int32_t   posY = 512;
    int32_t fbResX = 320;
    int32_t fbResY = 180;

    int32_t resolution[2] = { fbResX, fbResY };

    HINSTANCE instance = (HINSTANCE)GetModuleHandle(NULL);

    config_t config = {
        { resX, resY }, 
        { posX, posY }, 

        true 
    };

    // OpenGL
    glwindow_t* window = CreateWindowGL(L"S2DE", instance, config);

    glshader_t*   outVertex = CreateShader("./assets/shaders/vert.vsh", "output-vertex", GL_VERTEX_SHADER);
    glshader_t* outFragment = CreateShader("./assets/shaders/draw.fsh", "output-fragment", GL_FRAGMENT_SHADER);
    if (outVertex == NULL) {
        return 1;
    }
    if (outFragment == NULL) {
        return 1;
    }

    glprogram_t* out = CreateProgram("output");
    AttachToProgram(out, outVertex);
    AttachToProgram(out, outFragment);
    UseProgram(out);
    SetUniformIVec2(out, "RenderResolution", resolution);
    SetUniformInt(out, "ForegroundTexture", 0);
    SetUniformInt(out, "PlayspaceTexture", 1);
    SetUniformInt(out, "BackgroundTexture", 2);

    gltexture_t* foregroundTexture = CreateTextureGL(
        0, 
        GL_RGBA8UI, 
        resolution[0], 
        resolution[1], 
        0, 
        GL_RGBA_INTEGER, 
        GL_UNSIGNED_BYTE, 

        GL_TEXTURE_MIN_FILTER, 
        GL_NEAREST, 
        GL_TEXTURE_MAG_FILTER, 
        GL_NEAREST, 

        NULL 
    );
    gltexture_t* playspaceTexture = CreateTextureGL(
        0, 
        GL_RGBA8UI, 
        resolution[0], 
        resolution[1], 
        0, 
        GL_RGBA_INTEGER, 
        GL_UNSIGNED_BYTE, 

        GL_TEXTURE_MIN_FILTER, 
        GL_NEAREST, 
        GL_TEXTURE_MAG_FILTER, 
        GL_NEAREST, 

        NULL 
    );
    gltexture_t* backgroundTexture = CreateTextureGL(
        0, 
        GL_RGBA8UI, 
        resolution[0], 
        resolution[1], 
        0, 
        GL_RGBA_INTEGER, 
        GL_UNSIGNED_BYTE, 

        GL_TEXTURE_MIN_FILTER, 
        GL_NEAREST, 
        GL_TEXTURE_MAG_FILTER, 
        GL_NEAREST, 

        NULL 
    );

    uint32_t triVBO;
    uint32_t triVAO;
    static const float triVertices[] = {
        // positions   // texture coordinates
        -3.0f,  1.0f,  -1.0f,  1.0f,
         1.0f, -3.0f,   1.0f, -1.0f,
         1.0f,  1.0f,   1.0f,  1.0f
    };
	glGenVertexArrays(1, &triVAO);
	glGenBuffers(1, &triVBO);
	glBindVertexArray(triVAO);
	glBindBuffer(GL_ARRAY_BUFFER, triVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triVertices), triVertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glDisable(GL_DEPTH_TEST);

    // SoftGL
    sglrstate_t*  state = InitializeSoftGL(resolution[0], resolution[1]);
    uint32_t skyTexture = CreateTextureFromPath(state, "./assets/textures/sky-low-res-doodle.png");
    uint32_t  skySprite = CreateSprite(state, resolution[0]/2, resolution[1]/2, 1280, 180, skyTexture, state->backgroundID);

    // Loop variables
    double         currentTime = (double)clock() / CLOCKS_PER_SEC;
    double   previousFrameTime = currentTime;
    double    previousTickTime = currentTime;
    double        previousTime = currentTime;
    double timeStepAccumulator = 0.0;
    double     timeStepCounter = 0.0;
    double            timeStep = 1.0/30.0;
    while(window->active) {
        currentTime = (double)clock() / CLOCKS_PER_SEC;
        double updateTime = currentTime - previousTime;
        previousTime = currentTime;

        timeStepAccumulator += updateTime;
        while (timeStepAccumulator >= timeStep) {
            timeStepCounter += timeStep;

            timeStepAccumulator -= timeStep;
        }

        if ((currentTime - previousFrameTime) >= (1.0/1.7e308)) {
            previousFrameTime = currentTime;

            glClearColor(0.1f, 0.1f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            // Clear rendertargets
            memset(GetTextureData(state, state->foregroundID), 0u, GetTextureSize(state, state->foregroundID));
            memset(GetTextureData(state,  state->playspaceID), 0u, GetTextureSize(state,  state->playspaceID));
            memset(GetTextureData(state, state->backgroundID), 0u, GetTextureSize(state, state->backgroundID));

            // Draw sprites
            for(uint32_t i = 0u; i < state->spriteCount; ++i) {
                DrawSprite(state, state->spriteIndices[i]);
            }

            // Send rendertargets to the GPU for rendering
            UpdateTextureGL(foregroundTexture, GetTextureData(state, state->foregroundID));
            UpdateTextureGL( playspaceTexture, GetTextureData(state,  state->playspaceID));
            UpdateTextureGL(backgroundTexture, GetTextureData(state, state->backgroundID));

            // Bind GPU texture objects to indices
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, foregroundTexture->id);
            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, playspaceTexture->id);
            glActiveTexture(GL_TEXTURE2);
            glBindTexture(GL_TEXTURE_2D, backgroundTexture->id);

            // Get the size of the client area of the window for framebuffer resolution
            RECT rect;
            if (GetClientRect(window->windowHandle, &rect) == 0) {
                window->active = false;
            }
            uint32_t  fbWidth = rect.right - rect.left;
            uint32_t fbHeight = rect.bottom - rect.top;
            int framebufferSize[2] = { (int)fbWidth, (int)fbHeight };
            // glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glViewport(0, 0, fbWidth, fbHeight);

            // Use shader and set framebuffer resolution
            UseProgram(out);
            SetUniformIVec2(out, "FrameResolution", framebufferSize);

            // Draw a big triangle
            glBindVertexArray(triVAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            SwapBuffers(window->deviceContext);
        }
        PollEventsGL(window);
    }

    // SoftGL
    DeleteSoftGL(state);

    // OpenGL
    DetachFromProgram(out, outVertex);
    DetachFromProgram(out, outFragment);
    DeleteProgram(out);
    DeleteShader(outVertex);
    DeleteShader(outFragment);

    DeleteTextureGL(foregroundTexture);
    DeleteTextureGL(playspaceTexture);
    DeleteTextureGL(backgroundTexture);
    DeleteWindowGL(window);

    return 0;
}
