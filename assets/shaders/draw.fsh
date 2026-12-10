#version 460 core

out vec3 finalColor;
layout(pixel_center_integer) in vec4 gl_FragCoord;

uniform usampler2D ForegroundTexture;
uniform usampler2D PlayspaceTexture;
uniform usampler2D BackgroundTexture;

uniform ivec2 RenderResolution;
uniform ivec2  FrameResolution;

in vec2 textureCoordinate;

void main() {
	vec2 uv = gl_FragCoord.xy / vec2(FrameResolution);
	uv = uv * 2.0 - 1.0;
	uv.x *= float(FrameResolution.x) / float(FrameResolution.y);
	uv.x *= float(RenderResolution.y) / float(RenderResolution.x);
	uv = uv * 0.5 + 0.5;
	if (clamp(uv + vec2(0.0, -0.0), 0.0, 1.0) != (uv + vec2(0.0, -0.0))) {
		finalColor = vec3(0.0);
		return;
	}
    vec4 foreground = vec4(texelFetch(ForegroundTexture, ivec2(uv * vec2(RenderResolution) - (1.0 / vec2(FrameResolution))), 0)) / 255.0;
    vec4  playspace = vec4(texelFetch(PlayspaceTexture, ivec2(uv * vec2(RenderResolution) - (1.0 / vec2(FrameResolution))), 0)) / 255.0;
    vec4 background = vec4(texelFetch(BackgroundTexture, ivec2(uv * vec2(RenderResolution) - (1.0 / vec2(FrameResolution))), 0)) / 255.0;
	vec3 combined = background.rgb;
	if (playspace.a > (2.0/255.0)) {
		combined = mix(combined, playspace.rgb, playspace.a);
	}
	if (foreground.a > (2.0/255.0)) {
		combined = mix(combined, foreground.rgb, foreground.a);
	}
	finalColor = combined;
}
