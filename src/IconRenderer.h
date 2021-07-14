#pragma once

#include <fstream>
#include <iostream>
#include "glm.hpp"
#include "Enum.h"
#include <string>
#include "Error.h"
#include "Camera.h"

#include "Shaders.h"
#include "stb_image.h"

#include "JsonParserAtlas.h"

class Icon;

class IconRenderer {
private:
	IconInfo getIconInfo(const std::string& iconName);

	std::map<std::string, quicktype::FrameValue> iconMetadata;

protected:
	static IconRenderer* iconRenderer_;
	IconRenderer();

	unsigned int atlasTextureBuffer;
	unsigned char* atlasBuffer;
	int bpp;

	unsigned int vao;
	unsigned int vbo;

	std::vector<float> iconVertices;
	std::vector<Icon*> icons;

	unsigned int iconShader;

public:

	IconRenderer(IconRenderer& other) = delete;
	/**
	 * Singletons should not be assignable.
	 */
	void operator=(const IconRenderer&) = delete;
	/**
	 * This is the static method that controls the access to the singleton
	 * instance. On the first run, it creates a singleton object and places it
	 * into the static field. On subsequent runs, it returns the client existing
	 * object stored in the static field.
	 */

	static IconRenderer* GetInstance();

	void init();
	void deinit();
	void render();

	Icon* addIcon(const std::string& iconName, glm::vec2 pos = glm::vec2(0.0f), glm::vec2 size = glm::vec2(10.0f), Pivot pivot = Pivot::TOP_LEFT, float zDepth = 0.0f);
	void updateIcon(Icon* icon);

	glm::vec2 atlasSize;
};
