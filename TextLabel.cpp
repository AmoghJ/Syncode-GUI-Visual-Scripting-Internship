#pragma once

#include "TextLabel.h"
#include "TextRenderer.h"

TextLabel::TextLabel(const std::string& _text, float _fontSize, BoundingBox bbox, glm::vec2 _pos, Pivot _pivot, float _zDepth) {
	text = _text;
	pos = _pos;
	pivot = _pivot;
	zDepth = _zDepth;
	box = bbox;
    fontSize = _fontSize;
}

void TextLabel::wrapHorizontalInBoundingBox() {

    const char* txt = text.c_str();

    float totalWidth = 0;

    //Calculate total width and skip over spaces (unicode 32)
    for (int i = 0; i < text.length(); i++) {
        GlyphInfo g1 = TextRenderer::GetInstance()->getGlyphInfo(txt[i]);

        if ((int)txt[i] == 32) {
            totalWidth += g1.advance * TextRenderer::GetInstance()->atlasInfo.fontSize * fontSize;
        }
        else if (g1.size.x != 0 && ((int)txt[i]) != 32) {
            totalWidth += (g1.advance) * TextRenderer::GetInstance()->atlasInfo.fontSize * fontSize;
        }
    }

    float scaleFactor = (box.x1 - box.x0) / totalWidth;

    fontSize *= scaleFactor;

    update = true;
}