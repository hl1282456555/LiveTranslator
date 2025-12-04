// NllbTranslator.hpp
#ifndef NLLB_TRANSLATOR_HPP
#define NLLB_TRANSLATOR_HPP

#include <string>

class NllbTranslator {

};

// NLLB-200 语言代码常量（部分常用语言）
namespace NllbLanguages {
    // 英语
    constexpr const char* ENGLISH = "eng_Latn";
    // 简体中文
    constexpr const char* CHINESE_SIMPLIFIED = "zho_Hans";
    // 繁体中文
    constexpr const char* CHINESE_TRADITIONAL = "zho_Hant";
    // 日语
    constexpr const char* JAPANESE = "jpn_Jpan";
    // 韩语
    constexpr const char* KOREAN = "kor_Hang";
    // 法语
    constexpr const char* FRENCH = "fra_Latn";
    // 德语
    constexpr const char* GERMAN = "deu_Latn";
    // 西班牙语
    constexpr const char* SPANISH = "spa_Latn";
    // 俄语
    constexpr const char* RUSSIAN = "rus_Cyrl";
    // 阿拉伯语
    constexpr const char* ARABIC = "arb_Arab";
    // 印地语
    constexpr const char* HINDI = "hin_Deva";
    // 葡萄牙语
    constexpr const char* PORTUGUESE = "por_Latn";
}

#endif // NLLB_TRANSLATOR_HPP