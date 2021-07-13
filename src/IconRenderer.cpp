#pragma once

#include "IconRenderer.h"
#include "Icon.h"

#include <stdio.h>

IconRenderer* IconRenderer::iconRenderer_ = nullptr;

IconRenderer::IconRenderer() {

}

IconRenderer* IconRenderer::GetInstance()
{
    /**
     * This is a safer way to create an instance. instance = new Singleton is
     * dangeruous in case two instance threads wants to access at the same time
     */
    if (iconRenderer_ == nullptr) {
        iconRenderer_ = new IconRenderer();
    }
    return iconRenderer_;
}


void IconRenderer::init() {

    std::ifstream i("icons/iconAtlas.json");
    nlohmann::json j;
    i >> j;

    quicktype::IconData data = nlohmann::json::parse(j.dump());

    atlasSize.x = data.get_meta().get_size().get_w();
    atlasSize.y = data.get_meta().get_size().get_h();

    iconMetadata = data.get_frames();

    int atlasWidth, atlasHeight;
    stbi_set_flip_vertically_on_load(1);
    atlasBuffer = stbi_load("icons/iconAtlas.png", &atlasWidth, &atlasHeight, &bpp, 4);

    i.close();

    glGenTextures(1, &atlasTextureBuffer);
    glBindTexture(GL_TEXTURE_2D, atlasTextureBuffer);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, atlasWidth, atlasHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, atlasBuffer);
    //glHint(GL_GENERATE_MIPMAP_HINT, GL_NICEST);
    //glGenerateMipmap(GL_TEXTURE_2D);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * iconVertices.size(), iconVertices.data(), GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, nullptr);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (GLvoid*)(sizeof(float)*3));


    //Initialize Shaders
    ShaderProgramSource source1 = ParseShader("res/shaders/Icon.shader");
    iconShader = CreateShader(source1.VertexSource, source1.FragmentSource);

    glBindTexture(GL_TEXTURE_2D, atlasTextureBuffer);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    //glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, 8);
    glActiveTexture(GL_TEXTURE0);
}

void IconRenderer::render() {

    glUseProgram(iconShader);
    glBindVertexArray(vao);

    GLCall(int mvp = glGetUniformLocation(iconShader, "u_MVP"));
    ASSERT(mvp != -1);
    GLCall(glUniformMatrix4fv(mvp, 1, GL_FALSE, &Camera::GetInstance()->getMVP()[0][0]));

    GLCall(int tex = glGetUniformLocation(iconShader, "mainTex"));
    ASSERT(tex != -1);
    GLCall(glUniform1i(tex, 0));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, atlasTextureBuffer);

    //TODO: need to figure out right number of vertices to render
    glDrawArrays(GL_TRIANGLES, 0, iconVertices.size()/5);
}

Icon* IconRenderer::addIcon(const std::string& iconName, glm::vec2 pos, glm::vec2 size, Pivot pivot, float zDepth) {
    Icon* icon = new Icon(iconName, pos, size, pivot, zDepth);
    icon->index = icons.size();
    icons.push_back(icon);

    glm::vec2 p1 = glm::vec2(pos.x, pos.y);
    glm::vec2 p2 = glm::vec2(pos.x, pos.y + size.y);
    glm::vec2 p3 = glm::vec2(pos.x + size.x, pos.y + size.y);
    glm::vec2 p4 = glm::vec2(pos.x + size.x, pos.y);

    IconInfo iconInfo = getIconInfo(iconName);

    glm::vec2 t1 = glm::vec2(iconInfo.pos.x / atlasSize.x, -iconInfo.pos.y / atlasSize.y);
    glm::vec2 t2 = glm::vec2(iconInfo.pos.x / atlasSize.x, -(iconInfo.pos.y + iconInfo.size.y) / atlasSize.y);
    glm::vec2 t3 = glm::vec2((iconInfo.pos.x + iconInfo.size.x) / atlasSize.x, -(iconInfo.pos.y + iconInfo.size.y) / atlasSize.y);
    glm::vec2 t4 = glm::vec2((iconInfo.pos.x + iconInfo.size.x) / atlasSize.x, -iconInfo.pos.y / atlasSize.y);


    //TODO: Add Pivot Functionality
    iconVertices.push_back(p1.x);
    iconVertices.push_back(p1.y);
    iconVertices.push_back(zDepth);
    iconVertices.push_back(t1.x);
    iconVertices.push_back(t1.y);

    iconVertices.push_back(p2.x);
    iconVertices.push_back(p2.y);
    iconVertices.push_back(zDepth);
    iconVertices.push_back(t2.x);
    iconVertices.push_back(t2.y);

    iconVertices.push_back(p3.x);
    iconVertices.push_back(p3.y);
    iconVertices.push_back(zDepth);
    iconVertices.push_back(t3.x);
    iconVertices.push_back(t3.y);

    iconVertices.push_back(p1.x);
    iconVertices.push_back(p1.y);
    iconVertices.push_back(zDepth);
    iconVertices.push_back(t1.x);
    iconVertices.push_back(t1.y);

    iconVertices.push_back(p3.x);
    iconVertices.push_back(p3.y);
    iconVertices.push_back(zDepth);
    iconVertices.push_back(t3.x);
    iconVertices.push_back(t3.y);

    iconVertices.push_back(p4.x);
    iconVertices.push_back(p4.y);
    iconVertices.push_back(zDepth);
    iconVertices.push_back(t4.x);
    iconVertices.push_back(t4.y);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * iconVertices.size(), iconVertices.data(), GL_DYNAMIC_DRAW);

    return icon;
}

void IconRenderer::deinit() {

    free(atlasBuffer);

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(iconShader);
    glDeleteTextures(1, &atlasTextureBuffer);

    for (int i = 0; i < icons.size(); i++) {
        delete icons.at(i);
    }
}

IconInfo IconRenderer::getIconInfo(const std::string& iconName) {
    IconInfo info;

    quicktype::FrameValue frameValue = iconMetadata.at(iconName);

    try
    {
        frameValue = iconMetadata.at(iconName);
    }
    catch (std::out_of_range& const e)
    {
        std::cerr << e.what() << std::endl;
    }

    info.pos.x = frameValue.get_frame().get_x();
    info.pos.y = frameValue.get_frame().get_y();
    info.size.x = frameValue.get_frame().get_w();
    info.size.y = frameValue.get_frame().get_h();

    return info;
}