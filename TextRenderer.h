#pragma once

#include <string>
#include <vector>
#include <map>
#include "glm.hpp"
#include "Error.h"
#include <Shaders.h>
#include "Camera.h"

#include "stb_truetype.h"
#include "stb_image.h"

#include "JsonParserAtlas.h"


class TextRenderer {
private:
	//TODO: figure out how to sequentially put vertices
	std::vector<glm::vec4> glyphVertices;

public:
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

	bool debug = false;
	

	struct GlyphInfo {
		glm::vec2 pos;
		glm::vec2 size;
		glm::vec4 uv;
		float advance;
		unsigned short unicode;
	};

	struct AtlasInfo {
		glm::vec2 size;
		float fontSize;
	} atlasInfo;

	//std::vector<GlyphInfo> glyphs;
	std::map<unsigned short, GlyphInfo> glyphs;

	TextRenderer();

	void initializeFont();
	void deinit();
    void render();

	void setText(const std::string& str);
};