//  To parse this JSON data, first install
//
//      json.hpp  https://github.com/nlohmann/json
//
//  Then include this file, and then do
//
//     IconData data = nlohmann::json::parse(jsonString);

#pragma once

#include "nlohmann/json.hpp"

#include <optional>
#include <stdexcept>
#include <regex>

namespace quicktype {
    using nlohmann::json;

    /*inline json get_untyped(const json& j, const char* property) {
        if (j.find(property) != j.end()) {
            return j.at(property).get<json>();
        }
        return json();
    }

    inline json get_untyped(const json& j, std::string property) {
        return get_untyped(j, property.data());
    }*/

    class SpriteSourceSizeClass {
    public:
        SpriteSourceSizeClass() = default;
        virtual ~SpriteSourceSizeClass() = default;

    private:
        int64_t x;
        int64_t y;
        int64_t w;
        int64_t h;

    public:
        const int64_t& get_x() const { return x; }
        int64_t& get_mutable_x() { return x; }
        void set_x(const int64_t& value) { this->x = value; }

        const int64_t& get_y() const { return y; }
        int64_t& get_mutable_y() { return y; }
        void set_y(const int64_t& value) { this->y = value; }

        const int64_t& get_w() const { return w; }
        int64_t& get_mutable_w() { return w; }
        void set_w(const int64_t& value) { this->w = value; }

        const int64_t& get_h() const { return h; }
        int64_t& get_mutable_h() { return h; }
        void set_h(const int64_t& value) { this->h = value; }
    };

    class Size {
    public:
        Size() = default;
        virtual ~Size() = default;

    private:
        int64_t w;
        int64_t h;

    public:
        const int64_t& get_w() const { return w; }
        int64_t& get_mutable_w() { return w; }
        void set_w(const int64_t& value) { this->w = value; }

        const int64_t& get_h() const { return h; }
        int64_t& get_mutable_h() { return h; }
        void set_h(const int64_t& value) { this->h = value; }
    };

    class FrameValue {
    public:
        FrameValue() = default;
        virtual ~FrameValue() = default;

    private:
        SpriteSourceSizeClass frame;
        bool rotated;
        bool trimmed;
        Size source_size;
        SpriteSourceSizeClass sprite_source_size;

    public:
        const SpriteSourceSizeClass& get_frame() const { return frame; }
        SpriteSourceSizeClass& get_mutable_frame() { return frame; }
        void set_frame(const SpriteSourceSizeClass& value) { this->frame = value; }

        const bool& get_rotated() const { return rotated; }
        bool& get_mutable_rotated() { return rotated; }
        void set_rotated(const bool& value) { this->rotated = value; }

        const bool& get_trimmed() const { return trimmed; }
        bool& get_mutable_trimmed() { return trimmed; }
        void set_trimmed(const bool& value) { this->trimmed = value; }

        const Size& get_source_size() const { return source_size; }
        Size& get_mutable_source_size() { return source_size; }
        void set_source_size(const Size& value) { this->source_size = value; }

        const SpriteSourceSizeClass& get_sprite_source_size() const { return sprite_source_size; }
        SpriteSourceSizeClass& get_mutable_sprite_source_size() { return sprite_source_size; }
        void set_sprite_source_size(const SpriteSourceSizeClass& value) { this->sprite_source_size = value; }
    };

    class Meta {
    public:
        Meta() = default;
        virtual ~Meta() = default;

    private:
        std::string app;
        std::string image;
        Size size;

    public:
        const std::string& get_app() const { return app; }
        std::string& get_mutable_app() { return app; }
        void set_app(const std::string& value) { this->app = value; }

        const std::string& get_image() const { return image; }
        std::string& get_mutable_image() { return image; }
        void set_image(const std::string& value) { this->image = value; }

        const Size& get_size() const { return size; }
        Size& get_mutable_size() { return size; }
        void set_size(const Size& value) { this->size = value; }
    };

    class IconData {
    public:
        IconData() = default;
        virtual ~IconData() = default;

    private:
        Meta meta;
        std::map<std::string, FrameValue> frames;

    public:
        const Meta& get_meta() const { return meta; }
        Meta& get_mutable_meta() { return meta; }
        void set_meta(const Meta& value) { this->meta = value; }

        const std::map<std::string, FrameValue>& get_frames() const { return frames; }
        std::map<std::string, FrameValue>& get_mutable_frames() { return frames; }
        void set_frames(const std::map<std::string, FrameValue>& value) { this->frames = value; }
    };
}

namespace nlohmann {
    void from_json(const json& j, quicktype::SpriteSourceSizeClass& x);
    void to_json(json& j, const quicktype::SpriteSourceSizeClass& x);

    void from_json(const json& j, quicktype::Size& x);
    void to_json(json& j, const quicktype::Size& x);

    void from_json(const json& j, quicktype::FrameValue& x);
    void to_json(json& j, const quicktype::FrameValue& x);

    void from_json(const json& j, quicktype::Meta& x);
    void to_json(json& j, const quicktype::Meta& x);

    void from_json(const json& j, quicktype::IconData& x);
    void to_json(json& j, const quicktype::IconData& x);

    inline void from_json(const json& j, quicktype::SpriteSourceSizeClass& x) {
        x.set_x(j.at("x").get<int64_t>());
        x.set_y(j.at("y").get<int64_t>());
        x.set_w(j.at("w").get<int64_t>());
        x.set_h(j.at("h").get<int64_t>());
    }

    inline void to_json(json& j, const quicktype::SpriteSourceSizeClass& x) {
        j = json::object();
        j["x"] = x.get_x();
        j["y"] = x.get_y();
        j["w"] = x.get_w();
        j["h"] = x.get_h();
    }

    inline void from_json(const json& j, quicktype::Size& x) {
        x.set_w(j.at("w").get<int64_t>());
        x.set_h(j.at("h").get<int64_t>());
    }

    inline void to_json(json& j, const quicktype::Size& x) {
        j = json::object();
        j["w"] = x.get_w();
        j["h"] = x.get_h();
    }

    inline void from_json(const json& j, quicktype::FrameValue& x) {
        x.set_frame(j.at("frame").get<quicktype::SpriteSourceSizeClass>());
        x.set_rotated(j.at("rotated").get<bool>());
        x.set_trimmed(j.at("trimmed").get<bool>());
        x.set_source_size(j.at("sourceSize").get<quicktype::Size>());
        x.set_sprite_source_size(j.at("spriteSourceSize").get<quicktype::SpriteSourceSizeClass>());
    }

    inline void to_json(json& j, const quicktype::FrameValue& x) {
        j = json::object();
        j["frame"] = x.get_frame();
        j["rotated"] = x.get_rotated();
        j["trimmed"] = x.get_trimmed();
        j["sourceSize"] = x.get_source_size();
        j["spriteSourceSize"] = x.get_sprite_source_size();
    }

    inline void from_json(const json& j, quicktype::Meta& x) {
        x.set_app(j.at("app").get<std::string>());
        x.set_image(j.at("image").get<std::string>());
        x.set_size(j.at("size").get<quicktype::Size>());
    }

    inline void to_json(json& j, const quicktype::Meta& x) {
        j = json::object();
        j["app"] = x.get_app();
        j["image"] = x.get_image();
        j["size"] = x.get_size();
    }

    inline void from_json(const json& j, quicktype::IconData& x) {
        x.set_meta(j.at("meta").get<quicktype::Meta>());
        x.set_frames(j.at("frames").get<std::map<std::string, quicktype::FrameValue>>());
    }

    inline void to_json(json& j, const quicktype::IconData& x) {
        j = json::object();
        j["meta"] = x.get_meta();
        j["frames"] = x.get_frames();
    }
}
