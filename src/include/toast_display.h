#pragma once

#include <cstdint>
#include <string>
#include <utility>

namespace bgm_toast {

inline bool HasJapaneseScript(const std::string& text) {
    const auto* p = reinterpret_cast<const unsigned char*>(text.data());
    const auto* end = p + text.size();
    while (p < end) {
        uint32_t cp = 0;
        if (*p < 0x80) {
            ++p;
            continue;
        }
        if ((*p & 0xE0) == 0xC0 && p + 1 < end) {
            cp = (static_cast<uint32_t>(*p & 0x1F) << 6) | static_cast<uint32_t>(p[1] & 0x3F);
            p += 2;
        } else if ((*p & 0xF0) == 0xE0 && p + 2 < end) {
            cp = (static_cast<uint32_t>(*p & 0x0F) << 12) |
                 (static_cast<uint32_t>(p[1] & 0x3F) << 6) |
                 static_cast<uint32_t>(p[2] & 0x3F);
            p += 3;
        } else if ((*p & 0xF8) == 0xF0 && p + 3 < end) {
            cp = (static_cast<uint32_t>(*p & 0x07) << 18) |
                 (static_cast<uint32_t>(p[1] & 0x3F) << 12) |
                 (static_cast<uint32_t>(p[2] & 0x3F) << 6) |
                 static_cast<uint32_t>(p[3] & 0x3F);
            p += 4;
        } else {
            ++p;
            continue;
        }

        if ((cp >= 0x3040 && cp <= 0x30FF) ||
            (cp >= 0x31F0 && cp <= 0x31FF) ||
            (cp >= 0x3400 && cp <= 0x9FFF) ||
            (cp >= 0xF900 && cp <= 0xFAFF) ||
            (cp >= 0xFF66 && cp <= 0xFF9D)) {
            return true;
        }
    }
    return false;
}

inline std::string AsciiLower(std::string value) {
    for (char& c : value) {
        if (c >= 'A' && c <= 'Z') {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return value;
}

inline std::string LocalizeAlbumName(const std::string& album) {
    if (album.empty()) {
        return album;
    }

    static const std::pair<const char*, const char*> kMap[] = {
        {"Trails of Cold Steel OST", u8"閃の軌跡 OST"},
        {"Trails of Cold Steel II OST", u8"閃の軌跡II OST"},
        {"Trails of Cold Steel III OST", u8"閃の軌跡III OST"},
        {"Trails of Cold Steel IV OST", u8"閃の軌跡IV OST"},
        {"Trails into Reverie OST", u8"創の軌跡 OST"},
        {"Trails in the Sky FC OST", u8"空の軌跡 FC OST"},
        {"The Legend of Heroes: Trails in the Sky FC OST", u8"空の軌跡 FC OST"},
        {"Trails in the Sky SC OST", u8"空の軌跡 SC OST"},
        {"Trails in the Sky the 3rd OST", u8"空の軌跡 the 3rd OST"},
        {"THE LEGEND OF HEROES VI SORA NO KISEKI ORIGINAL SOUND TRACK", u8"空の軌跡 OST"},
        {"THE LEGEND OF HEROES SORA NO KISEKI SC ORIGINAL SOUND TRACK", u8"空の軌跡 SC OST"},
        {"THE LEGEND OF HEROES SORA NO KISEKI THE 3RD ORIGINAL SOUND TRACK", u8"空の軌跡 the 3rd OST"},
        {"Ys VI: The Ark of Napishtim OST", u8"イースVI ナピシュテムの匣 OST"},
        {"Ys SEVEN ORIGINAL SOUND TRACK", u8"イース7 OST"},
        {"Ys Memories of Celceta OST", u8"イース セルセタの樹海 OST"},
        {"Ys The Oath in Felghana OST", u8"イース -フェルガナの誓い- OST"},
        {"Ys -THE OATH IN FELGHANA- ORIGINAL SOUND TRACK", u8"イース -フェルガナの誓い- OST"},
        {"Ys Origin OST", u8"イース・オリジン OST"},
        {"Ys Origin Original Sound Track", u8"イース・オリジン OST"},
        {"The Legend of Nayuta: Boundless Trails OST", u8"那由多の軌跡 OST"},
        {"Tokyo Xanadu OST", u8"東亰ザナドゥ OST"},
        {"Tokyo Xanadu OST II =eX+", u8"東亰ザナドゥ OST II =eX+"},
        {"Xanadu Next Original Sound Track", u8"ザナドゥ・ネクスト OST"},
        {"ZWEI2 Original Soundtrack", u8"ツヴァイ2 OST"},
        {"Zwei!! Original Sound Track", u8"ツヴァイ!! OST"},
        {"\"zwei!!\" SUPER ARRANGE VERSION", u8"ツヴァイ!! SUPER ARRANGE VERSION"},
        {"\"Gurumin\" Original Sound Track", u8"ぐるみん OST"},
    };

    const std::string lowered = AsciiLower(album);
    for (const auto& entry : kMap) {
        if (album == entry.first || lowered == AsciiLower(entry.first)) {
            return entry.second;
        }
    }
    return album;
}

struct ToastNames {
    std::string primary;
    std::string secondary;
};

inline ToastNames BuildToastNames(
    const std::string& englishName,
    const std::string& japaneseName,
    bool japaneseFirst,
    bool showSecondaryLanguage
) {
    ToastNames names;
    const bool hasJapanese = HasJapaneseScript(japaneseName);
    if (japaneseFirst && hasJapanese) {
        names.primary = japaneseName;
        if (showSecondaryLanguage && !englishName.empty() && englishName != japaneseName) {
            names.secondary = "(" + englishName + ")";
        }
    } else {
        names.primary = englishName;
        if (showSecondaryLanguage && hasJapanese) {
            names.secondary = "(" + japaneseName + ")";
        }
    }
    return names;
}

}  // namespace bgm_toast
