#pragma once

#include <string>
#include <vector>
#include <map>
#include "glm.hpp"
#include "Error.h"
#include <Shaders.h>
#include "Camera.h"
#include "Enum.h"

#include "stb_truetype.h"
#include "stb_image.h"

#include "JsonParserAtlas.h"

class TextLabel;

class TextRenderer {

private:
	//TODO: figure out how to sequentially put vertices
	std::vector<float> glyphVertices;

protected:

	static TextRenderer* textRenderer_;

	TextRenderer();

public:

	TextRenderer(TextRenderer& other) = delete;
	/**
	 * Singletons should not be assignable.
	 */
	void operator=(const TextRenderer&) = delete;
	/**
	 * This is the static method that controls the access to the singleton
	 * instance. On the first run, it creates a singleton object and places it
	 * into the static field. On subsequent runs, it returns the client existing
	 * object stored in the static field.
	 */

	static TextRenderer* GetInstance();


	unsigned char* atlasBuffer;
	unsigned char* bitmap;

    unsigned int textShader;
	unsigned int debugShader;

	int atlasWidth;
	int atlasHeight;
	int bpp;

	unsigned int atlasTextureBuffer;
	unsigned int vao;
	unsigned int vbo;

	bool glyphDebug = false;

	bool bbDebug = false;
	unsigned int bbVAO;
	unsigned int bbVBO;
	std::vector<glm::vec4> bbVertices;


	AtlasInfo atlasInfo;

	//std::vector<GlyphInfo> glyphs;
	std::map<unsigned short, GlyphInfo> glyphs;
	std::vector<TextLabel*> labels;

	void initializeFont();
	void deinit();
    void render();

	TextLabel* addText(const std::string& text,BoundingBox bbox, float fontSize = 1.0f, glm::vec2 pos = glm::vec2(0.0f, 0.0f), Pivot _pivot = Pivot::BOTTOM_LEFT, float zDepth = 0.0f);

	void enableGlyphBox();
	void enableBoundingBox();

	GlyphInfo getGlyphInfo(char c);
	AtlasInfo getAtlasInfo();

	void updateLabel(TextLabel* label);
};