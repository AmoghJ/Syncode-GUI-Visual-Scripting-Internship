#pragma once

#include "TextRenderer.h"

#include <stdio.h>

TextRenderer::TextRenderer() {

}

void TextRenderer::initializeFont() {


    std::ifstream i("atlas.json");
    nlohmann::json j;
    i >> j;

    quicktype::FontData data = nlohmann::json::parse(j.dump());

    quicktype::Atlas atlas = data.get_atlas();

    atlasInfo.size = glm::vec2(atlas.get_width(), atlas.get_height());
    atlasInfo.fontSize = atlas.get_size();

    std::vector<quicktype::Glyph> glyphsJson = data.get_glyphs();

    for (int i = 0; i < glyphsJson.size(); i++) {
        GlyphInfo glyph;
        quicktype::Glyph g = glyphsJson.at(i);

        if (g.get_plane_bounds() != NULL) {
            glyph.pos = glm::vec2(g.get_plane_bounds()->get_left(), g.get_plane_bounds()->get_bottom());
            glyph.size = glm::vec2(g.get_plane_bounds()->get_right() - g.get_plane_bounds()->get_left(), g.get_plane_bounds()->get_top()-g.get_plane_bounds()->get_bottom());
        }

        if (g.get_atlas_bounds() != NULL)
            glyph.uv = glm::vec4(g.get_atlas_bounds()->get_left(), g.get_atlas_bounds()->get_bottom(), g.get_atlas_bounds()->get_right(), g.get_atlas_bounds()->get_top());

        if (g.get_advance() != NULL)
            glyph.advance = g.get_advance();

        if (g.get_unicode() != NULL)
            glyph.unicode = g.get_unicode();

        glyphs.emplace(glyph.unicode, glyph);
    }

    stbi_set_flip_vertically_on_load(1);
    atlasBuffer = stbi_load("atlas.png", &atlasWidth, &atlasHeight, &bpp, 4);
  

    glGenTextures(1, &atlasTextureBuffer);
    glBindTexture(GL_TEXTURE_2D, atlasTextureBuffer);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, atlasWidth, atlasHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, atlasBuffer);
    glHint(GL_GENERATE_MIPMAP_HINT, GL_NICEST);
    glGenerateMipmap(GL_TEXTURE_2D);
    

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float)*4*glyphVertices.size(), glyphVertices.data(), GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, nullptr);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, (GLvoid*)(sizeof(float)*2));


    //Initialize Shaders
    ShaderProgramSource source = ParseShader("res/shaders/Text.shader");
    textShader = CreateShader(source.VertexSource, source.FragmentSource);

    ShaderProgramSource source1 = ParseShader("res/shaders/Basic.shader");
    debugShader = CreateShader(source1.VertexSource, source1.FragmentSource);

    glBindTexture(GL_TEXTURE_2D, atlasTextureBuffer);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 8);
    glActiveTexture(GL_TEXTURE0);
}

void TextRenderer::setText(const std::string& str) {
   
    const char* txt = str.c_str();

    float offsetX = 0;

    for (int i = 0; i < str.length(); i++) {

        GlyphInfo g1 = glyphs.at((int)txt[i]);

        if (g1.size.x != 0 && g1.size.y != 0) {

            glyphVertices.push_back(glm::vec4((g1.pos.x + offsetX) * atlasInfo.fontSize, -g1.pos.y * atlasInfo.fontSize, g1.uv.x / atlasInfo.size.x, g1.uv.y / atlasInfo.size.y));
            glyphVertices.push_back(glm::vec4((g1.pos.x + g1.size.x + offsetX) * atlasInfo.fontSize, -(g1.pos.y + g1.size.y) * atlasInfo.fontSize, g1.uv.z / atlasInfo.size.x, g1.uv.w / atlasInfo.size.y));
            glyphVertices.push_back(glm::vec4((g1.pos.x + offsetX) * atlasInfo.fontSize, -(g1.pos.y + g1.size.y) * atlasInfo.fontSize, g1.uv.x / atlasInfo.size.x, g1.uv.w / atlasInfo.size.y));

            glyphVertices.push_back(glm::vec4((g1.pos.x + g1.size.x + offsetX) * atlasInfo.fontSize, -(g1.pos.y + g1.size.y) * atlasInfo.fontSize, g1.uv.z / atlasInfo.size.x, g1.uv.w / atlasInfo.size.y));
            glyphVertices.push_back(glm::vec4((g1.pos.x + offsetX) * atlasInfo.fontSize, -g1.pos.y * atlasInfo.fontSize, g1.uv.x / atlasInfo.size.x, g1.uv.y / atlasInfo.size.y));
            glyphVertices.push_back(glm::vec4((g1.pos.x + g1.size.x + offsetX) * atlasInfo.fontSize, -g1.pos.y * atlasInfo.fontSize, g1.uv.z / atlasInfo.size.x, g1.uv.y / atlasInfo.size.y));
        }

        offsetX += g1.advance;
    }

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 4 * glyphVertices.size(), glyphVertices.data(), GL_DYNAMIC_DRAW);

}

void TextRenderer::render() {
    
    glBindVertexArray(vao);

    glUseProgram(textShader);

    GLCall(int mvp = glGetUniformLocation(textShader, "u_MVP"));
    ASSERT(mvp != -1);
    GLCall(glUniformMatrix4fv(mvp, 1, GL_FALSE, &Camera::GetInstance()->getMVP()[0][0]));

    GLCall(int tex = glGetUniformLocation(textShader, "mainTex"));
    ASSERT(tex != -1);
    GLCall(glUniform1f(tex, 0));

    glDrawArrays(GL_TRIANGLES, 0, glyphVertices.size());

    if (debug) {
        glUseProgram(debugShader);

        GLCall(int mvp1 = glGetUniformLocation(textShader, "u_MVP"));
        ASSERT(mvp1 != -1);
        GLCall(glUniformMatrix4fv(mvp1, 1, GL_FALSE, &Camera::GetInstance()->getMVP()[0][0]));

        glDrawArrays(GL_LINES, 0, glyphVertices.size());
    }
}

void TextRenderer::deinit() {
    free(atlasBuffer);
    //free(bitmap);

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1,&vbo);
    glDeleteProgram(textShader);
    glDeleteProgram(debugShader);
}