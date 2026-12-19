#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: Codex
 @Date: 2026/11/23 14:51:35

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

	  https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef C4_COMMON_FILE_KEY_QUERY_H
#define C4_COMMON_FILE_KEY_QUERY_H

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FileKeyQuery : public oatpp::DTO {
    DTO_INIT(FileKeyQuery, DTO);
    API_DTO_FIELD_REQUIRE(oatpp::String, fileKey, ZH_WORDS_GETTER("file.field.fileKey"), true);

    static bool isValidStorageKey(const std::string& key) {
        constexpr size_t MAX_KEY_LENGTH = 200;
        const auto separator = key.find('/');
        return key.size() <= MAX_KEY_LENGTH && separator != std::string::npos && separator > 0
            && key.back() != '/' && key.find("..") == std::string::npos
            && key.compare(0, 2, "./") != 0 && key.find("//") == std::string::npos
            && key.find("/./") == std::string::npos && key.compare(key.size() - 2, 2, "/.") != 0
            && key.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/-_.") == std::string::npos;
    }

    std::string validate() const {
        if (!fileKey || fileKey->empty()) return ZH_WORDS_GETTER("file.validation.required");
        return isValidStorageKey(*fileKey) ? std::string{} : ZH_WORDS_GETTER("file.validation.invalid");
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // C4_COMMON_FILE_KEY_QUERY_H
