//
// Created by alexa on 27/08/2026.
//

#ifndef CMONEY_OBFUSCATE_H
#define CMONEY_OBFUSCATE_H
#include <string>

inline std::string transform(std::string data) {
    const static std::string KEY = "c$M0ney_v1_8f9a2bZc0E3a7f4D91F6b8";

    while (!data.empty() && data.back() == '\0') {
        data.pop_back();
    }

    for (size_t i = 0; i < data.size(); ++i) {
        data[i] ^= KEY[i % KEY.size()];
    }

    return data;
}


#endif //CMONEY_OBFUSCATE_H
